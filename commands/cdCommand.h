#pragma once
#include "../command.h"

class CdCommand : public Command {
public:
    std::string name() const override { return "cd"; }
    void execute(const ParsedLine& line, ShellState& state) override {
        if (line.args.size() > 1) throw std::runtime_error("too many arguments");
        
        std::string target = line.args.empty() ? "~" : line.args[0];
        Node* node = nullptr;
        try {
            node = resolve(target, state);
        } catch (const std::exception& e) {
            throw std::runtime_error(target + ": " + e.what());
        }
        if (node->type != NodeType::DIRECTORY) {
            throw std::runtime_error(target + ": Not a directory");
        }
        state.cwd = node;
    }
};
