#pragma once
#include "../command.h"
#include <memory>

class MvCommand : public Command {
public:
    std::string name() const override { return "mv"; }
    void execute(const ParsedLine& line, ShellState& state) override {
        if (line.args.empty()) throw std::runtime_error("missing file operand");
        if (line.args.size() == 1) throw std::runtime_error("missing destination file operand after '" + line.args[0] + "'");

        std::vector<std::string> sources(line.args.begin(), line.args.end() - 1);
        std::string dest = line.args.back();

        char mode = 'f';
        for (char opt : line.options) {
            if (opt == 'i' || opt == 'f' || opt == 'n') mode = opt;
        }
        bool verbose = hasOption(line, 'v');

        Node* destNode = nullptr;
        bool destExists = true;
        try {
            destNode = resolve(dest, state);
        } catch (...) {
            destExists = false;
        }

        if (sources.size() > 1 && (!destExists || destNode->type != NodeType::DIRECTORY)) {
            throw std::runtime_error("target '" + dest + "' is not a directory");
        }

        for (const auto& src : sources) {
            Node* srcNode = nullptr;
            try {
                srcNode = resolve(src, state);
            } catch (const std::exception& e) {
                throw std::runtime_error("cannot stat '" + src + "': " + e.what());
            }

            if (srcNode->name == "/" || src == "." || src == "..") {
                throw std::runtime_error("cannot move '" + src + "' to '" + dest + "': Device or resource busy");
            }

            std::string targetPath;
            std::string targetName;
            Node* targetParent = nullptr;

            if (destExists && destNode->type == NodeType::DIRECTORY) {
                targetParent = destNode;
                targetName = srcNode->name;
                targetPath = dest + (dest.back() == '/' ? "" : "/") + targetName;
            } else {
                size_t slash = dest.find_last_of('/');
                std::string parentPath = (slash == std::string::npos) ? "." : (slash == 0 ? "/" : dest.substr(0, slash));
                targetName = (slash == std::string::npos) ? dest : dest.substr(slash + 1);
                targetPath = dest;
                try {
                    targetParent = resolve(parentPath, state);
                    if (targetParent->type != NodeType::DIRECTORY) throw std::runtime_error(dest + ": Not a directory");
                } catch (const std::exception&) {
                    throw std::runtime_error("cannot move '" + src + "' to '" + dest + "': No such file or directory");
                }
            }

            Node* existing = targetParent->children.count(targetName) ? targetParent->children[targetName].get() : nullptr;

            if (srcNode == existing) {
                throw std::runtime_error("'" + src + "' and '" + targetPath + "' are the same file");
            }

            if (srcNode->type == NodeType::DIRECTORY && targetParent->isDescendantOf(srcNode)) {
                throw std::runtime_error("cannot move '" + src + "' to a subdirectory of itself, '" + targetPath + "'");
            }

            if (existing) {
                if (srcNode->type == NodeType::DIRECTORY && existing->type != NodeType::DIRECTORY)
                    throw std::runtime_error("cannot overwrite non-directory '" + targetPath + "' with directory '" + src + "'");
                if (srcNode->type != NodeType::DIRECTORY && existing->type == NodeType::DIRECTORY)
                    throw std::runtime_error("cannot overwrite directory '" + targetPath + "' with non-directory");

                if (mode == 'n') continue;
                if (mode == 'i') {
                    std::cout << "mv: overwrite '" << targetPath << "'? ";
                    std::string ans;
                    std::getline(std::cin, ans);
                    if (ans.empty() || (ans[0] != 'y' && ans[0] != 'Y')) continue;
                }
                targetParent->children.erase(targetName);
            }

            Node* oldParent = srcNode->parent;
            auto nodePtr = std::move(oldParent->children[srcNode->name]);
            oldParent->children.erase(srcNode->name);
            
            nodePtr->name = targetName;
            nodePtr->parent = targetParent;
            targetParent->children[targetName] = std::move(nodePtr);

            if (verbose) {
                std::cout << "renamed '" << src << "' -> '" << targetPath << "'\n";
            }
        }
    }
};