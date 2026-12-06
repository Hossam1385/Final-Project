#pragma once
#include "../command.h"

class NanoCommand : public Command {
public:
    std::string name() const override { return "nano"; }
    void execute(const ParsedLine& line, ShellState& state) override {
        if (line.args.empty()) throw std::runtime_error("missing file operand");
        if (line.args.size() > 1) throw std::runtime_error("too many arguments");

        std::string path = line.args[0];
        Node* fileNode = nullptr;

        try {
            fileNode = resolve(path, state);
            if (fileNode->type == NodeType::DIRECTORY) {
                throw std::runtime_error(path + ": Is a directory");
            }
        } catch (const std::exception& e) {
            std::string parentPath = ".";
            std::string fileName = path;
            size_t slash = path.find_last_of('/');
            if (slash != std::string::npos) {
                parentPath = (slash == 0) ? "/" : path.substr(0, slash);
                fileName = path.substr(slash + 1);
            }
            Node* parent = nullptr;
            try {
                parent = resolve(parentPath, state);
                if (parent->type != NodeType::DIRECTORY) throw std::runtime_error(path + ": Not a directory");
            } catch (const std::exception&) {
                throw std::runtime_error(path + ": No such file or directory");
            }
            
            auto newNode = std::make_unique<Node>(NodeType::FILE, fileName, parent);
            newNode->type = NodeType::FILE;
            newNode->name = fileName;
            newNode->parent = parent;
            fileNode = newNode.get();
            parent->children[fileName] = std::move(newNode);
        }

        std::string input;
        std::string newContent = "";
        while (std::getline(std::cin, input)) {
            if (input == ":wq") {
                fileNode->content += newContent;
                std::cout << "[nano] saved '" << path << "' (" << fileNode->content.size() << " bytes)\n";
                return;
            } else if (input == ":q") {
                return;
            }
            newContent += input + "\n";
        }
    }
};