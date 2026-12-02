#pragma once

#include <string>
#include "node.h"

class FileSystem {
private:
    std::unique_ptr<Node> root;
    Node* home;

    void buildInitialFileSystem();
    Node* createDirectory(Node* parent, const std::string& name);
    Node* createFile(Node* parent, const std::string& name, const std::string& content);

public:
    FileSystem();
    
    // Getter ها
    Node* getRoot() const;
    Node* getHome() const;

    Node* resolve(const std::string& path, Node* cwd) const;

    std::string getAbsolutePath(Node* node) const;

    std::string getDisplayPath(Node* node) const;
};