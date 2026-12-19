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

        if (sources.size() > 1 && (!destExists || !destNode->isDirectory())) {
            throw std::runtime_error("target '" + dest + "' is not a directory");
        }

        for (const auto& src : sources) {
            Node* srcNode = nullptr;
            try {
                srcNode = resolve(src, state);
            } catch (const std::exception& e) {
                throw std::runtime_error("cannot stat '" + src + "': " + e.what());
            }

            if (srcNode->getName() == "/" || src == "." || src == "..") {
                throw std::runtime_error("cannot move '" + src + "' to '" + dest + "': Device or resource busy");
            }

            std::string targetPath;
            std::string targetName;
            Node* targetParent = nullptr;

            if (destExists && destNode->isDirectory()) {
                targetParent = destNode;
                targetName = srcNode->getName();
                targetPath = dest + (dest.back() == '/' ? "" : "/") + targetName;
            } else {
                size_t slash = dest.find_last_of('/');
                std::string parentPath = (slash == std::string::npos) ? "." : (slash == 0 ? "/" : dest.substr(0, slash));
                targetName = (slash == std::string::npos) ? dest : dest.substr(slash + 1);
                targetPath = dest;
                try {
                    targetParent = resolve(parentPath, state);
                    if (!targetParent->isDirectory()) throw std::runtime_error(dest + ": Not a directory");
                } catch (const std::exception&) {
                    throw std::runtime_error("cannot move '" + src + "' to '" + dest + "': No such file or directory");
                }
            }

            auto& targetChildren = targetParent->getChildren();
            Node* existing = targetChildren.count(targetName) ? targetChildren[targetName].get() : nullptr;

            if (srcNode == existing) {
                throw std::runtime_error("'" + src + "' and '" + targetPath + "' are the same file");
            }

            if (srcNode->isDirectory() && targetParent->isDescendantOf(srcNode)) {
                throw std::runtime_error("cannot move '" + src + "' to a subdirectory of itself, '" + targetPath + "'");
            }

            if (existing) {
                if (srcNode->isDirectory() && !existing->isDirectory())
                    throw std::runtime_error("cannot overwrite non-directory '" + targetPath + "' with directory '" + src + "'");
                if (!srcNode->isDirectory() && existing->isDirectory())
                    throw std::runtime_error("cannot overwrite directory '" + targetPath + "' with non-directory");

                if (mode == 'n') continue;
                if (mode == 'i') {
                    (*state.out) << "mv: overwrite '" << targetPath << "'? ";
                    std::string ans;
                    std::getline(*state.in, ans);
                    if (ans.empty() || (ans[0] != 'y' && ans[0] != 'Y')) continue;
                }
                targetChildren.erase(targetName);
            }

            Node* oldParent = srcNode->getParent();
            auto& oldChildren = oldParent->getChildren();
            auto nodePtr = std::move(oldChildren[srcNode->getName()]);
            oldChildren.erase(srcNode->getName());
            
            nodePtr->setName(targetName);
            nodePtr->setParent(targetParent);
            targetChildren[targetName] = std::move(nodePtr);

            if (verbose) {
                (*state.out) << "renamed '" << src << "' -> '" << targetPath << "'\n";
            }
        }
    }
};