#pragma once
#include "../command.h"

class BigDashColorCommand : public Command {
public:
    std::string name() const override { return "BigDash-color"; }

    void execute(const ParsedLine& line, ShellState& state) override {
        if (line.args.empty()) {
            state.colorEnabled = !state.colorEnabled;
        } else if (line.args.size() == 1) {
            const std::string& arg = line.args[0];
            if (arg == "on") state.colorEnabled = true;
            else if (arg == "off") state.colorEnabled = false;
            else throw std::runtime_error("BigDash-color: invalid argument '" + arg + "' (use on/off)");
        } else {
            throw std::runtime_error("too many arguments");
        }
        if (state.colorEnabled) (*state.out) << "[BigDash-color] Color mode ON\n";
        else (*state.out) << "[BigDash-color] Color mode OFF\n";
    }
};