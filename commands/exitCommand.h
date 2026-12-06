#pragma once
#include "../command.h"

class ExitCommand : public Command {
public:
    std::string name() const override { return "exit"; }
    void execute(const ParsedLine& line, ShellState& state) override {
        if (!line.args.empty()) {
            throw std::runtime_error("too many arguments");
        }
        state.running = false;
    }
};