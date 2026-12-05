// pwdCommand.h
#pragma once
#include "command.h"

class PwdCommand : public Command {
public:
    std::string name() const override { return "pwd"; }
    void execute(const ParsedLine& line, ShellState& state) override {
        if (!line.args.empty()) {
            throw std::runtime_error("too many arguments");
        }
        
        std::vector<std::string> parts;
        Node* curr = state.cwd;
        while (curr != nullptr && curr != state.root) {
            parts.push_back(curr->name);
            curr = curr->parent;
        }
        if (curr == state.root && parts.empty()) {
            std::cout << "/" << std::endl;
            return;
        }
        std::cout << "/";
        for (int i = parts.size() - 1; i >= 0; --i) {
            std::cout << parts[i] << (i == 0 ? "" : "/");
        }
        std::cout << std::endl;
    }
};