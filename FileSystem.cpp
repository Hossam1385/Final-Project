#include "FileSystem.h"
#include <sstream>
#include <stdexcept>
#include <vector>

FileSystem::FileSystem() {
    buildInitialFileSystem();
}

Node* FileSystem::getRoot() const { return root.get(); }
Node* FileSystem::getHome() const { return home; }

Node* FileSystem::createDirectory(Node* parent, const std::string& name) {
    auto dir = std::make_unique<Directory>(name, parent);
    Node* rawPtr = dir.get();
    parent->getChildren()[name] = std::move(dir);
    return rawPtr;
}

Node* FileSystem::createFile(Node* parent, const std::string& name, const std::string& content) {
    auto file = std::make_unique<File>(name, parent);
    file->setContent(content);
    Node* rawPtr = file.get();
    parent->getChildren()[name] = std::move(file);
    return rawPtr;
}

void FileSystem::buildInitialFileSystem() {
    root = std::make_unique<Directory>("/");
    Node* rootPtr = root.get();

    Node* bin = createDirectory(rootPtr, "bin");
    Node* etc = createDirectory(rootPtr, "etc");
    Node* homeDir = createDirectory(rootPtr, "home");
    Node* rootDir = createDirectory(rootPtr, "root");
    Node* tmp = createDirectory(rootPtr, "tmp");
    Node* usr = createDirectory(rootPtr, "usr");
    Node* var = createDirectory(rootPtr, "var");
    Node* dev = createDirectory(rootPtr, "dev");

    createFile(etc, "fstab", "/dev/sda1 / ext4 defaults 0 1\n");
    createFile(etc, "hosts", "127.0.0.1 localhost\n");
    createFile(etc, "passwd", "ali:x:1000:1000\nroot:x:0:0\n");
    createFile(dev, "sda1", "");

    home = createDirectory(homeDir, "ali");
    
    createDirectory(home, "Desktop");
    Node* documents = createDirectory(home, "Documents");
    createDirectory(home, "Downloads");
    createDirectory(home, "Pictures");
    Node* lab = createDirectory(home, "lab");
    Node* src = createDirectory(home, "src");
    createDirectory(home, "milad");
    createDirectory(home, "reza");

    createFile(home, ".bashrc", "# bashrc\n");
    createFile(home, ".hidden", "");
    createFile(home, "Zed.txt", "");
    createFile(home, "a.txt", "");
    createFile(home, "ad12.py", "");
    createFile(home, "b.txt", "");
    createFile(home, "bg9x.py", "");
    createFile(home, "main.cpp", "");
    createFile(home, "name01.txt", "");
    createFile(home, "name02.py", "");
    createFile(home, "nameab.py", "");
    createFile(home, "notes.txt", "");

    createFile(documents, "notes.txt", "line 1\nline 2\nline 3\n");
    createFile(documents, "students.csv", "Name, Age, City\nAli, 20, Tehran\nSara, 22, Shiraz\nAmir, 19, Tabriz\n");
    createFile(documents, "main.cpp", "int main() {\n    return 0;\n}\n");

    createFile(lab, "x.py", "");
    createFile(src, "x.py", "");
}

Node* FileSystem::resolve(const std::string& path, Node* cwd) const {
    if (path.empty()) return cwd;

    Node* current;
    std::string cleanPath = path;

    if (cleanPath[0] == '/') {
        current = root.get();
    } else if (cleanPath[0] == '~') {
        current = home;
        if (cleanPath.length() > 1 && cleanPath[1] == '/') {
            cleanPath = cleanPath.substr(1);
        } else if (cleanPath == "~") {
            return home;
        }
    } else {
        current = cwd;
    }

    std::stringstream ss(cleanPath);
    std::string segment;
    std::vector<std::string> parts;

    while (std::getline(ss, segment, '/')) {
        if (segment == "" || segment == ".") continue;
        parts.push_back(segment);
    }

    for (size_t i = 0; i < parts.size(); ++i) {
        const std::string& part = parts[i];
        
        if (part == "..") {
            if (current->getParent() != nullptr) {
                current = current->getParent();
            }
        } else {
            auto& children = current->getChildren();
            auto it = children.find(part);
            if (it == children.end()) {
                throw std::runtime_error("No such file or directory");
            }
            current = it->second.get();
            if (current->isFile() && i < parts.size() - 1) {
                throw std::runtime_error("Not a directory");
            }
        }
    }
    return current;
}

std::string FileSystem::getAbsolutePath(Node* node) const {
    if (node == root.get()) return "/";
    std::vector<std::string> parts;
    Node* curr = node;
    while (curr != nullptr && curr != root.get()) {
        parts.push_back(curr->getName());
        curr = curr->getParent();
    }
    std::string result = "";
    for (int i = parts.size() - 1; i >= 0; --i) {
        result += "/" + parts[i];
    }
    return result.empty() ? "/" : result;
}

std::string FileSystem::getDisplayPath(Node* node) const {
    std::string absPath = getAbsolutePath(node);
    std::string homePath = getAbsolutePath(home);
    if (absPath == homePath) return "~";
    if (absPath.find(homePath + "/") == 0) {
        return "~" + absPath.substr(homePath.length());
    }
    return absPath;
}