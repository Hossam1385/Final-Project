#pragma once
#include "../command.h"
#include <map>
#include <iomanip>
#include <algorithm>

class LsCommand : public Command {
public:
    std::string name() const override { return "ls"; }
    void execute(const ParsedLine& line, ShellState& state) override {
        bool opt_l = hasOption(line, 'l');
        bool opt_a = hasOption(line, 'a');
        bool color = state.colorEnabled;

        std::vector<std::string> args = line.args;
        if (args.empty()) args.push_back(".");

        std::vector<std::pair<std::string, Node*>> files;
        std::vector<std::pair<std::string, Node*>> dirs;

        for (const auto& arg : args) {
            try {
                Node* n = resolve(arg, state);
                if (n->isDirectory()) dirs.push_back({arg, n});
                else files.push_back({arg, n});
            } catch (const std::exception& e) {
                throw std::runtime_error("cannot access '" + arg + "': " + e.what());
            }
        }

        bool printed_something = false;

        for (const auto& f : files) {
            printItem(f.first, f.second, opt_l, state, color);
            printed_something = true;
        }

        for (const auto& d : dirs) {
            if (args.size() > 1) {
                if (printed_something) (*state.out) << "\n";
                (*state.out) << d.first << ":\n";
            }
            if (opt_a) {
                printItem(".", d.second, opt_l, state, color, true);
                printItem("..", d.second->getParent() ? d.second->getParent() : d.second, opt_l, state, color, true);
            }
            for (const auto& child : d.second->getChildren()) {
                if (!opt_a && child.first[0] == '.') continue;
                printItem(child.first, child.second.get(), opt_l, state, color, false);
            }
            printed_something = true;
        }
    }

private:
    void printItem(const std::string& name, Node* n, bool opt_l, ShellState& state, bool colorEnabled = false, bool is_dot = false) {
        std::string display = name;

        if (colorEnabled && !is_dot) {
            if (n->isDirectory()) {
                display = "\033[1;34m" + name + "\033[0m";
            } else if (!name.empty() && name[0] == '.') {
                display = "\033[2;37m" + name + "\033[0m";
            } else if ((name.size() >= 4 && name.substr(name.size() - 4) == ".cpp") ||
                       (name.size() >= 2 && name.substr(name.size() - 2) == ".h")) {
                display = "\033[1;32m" + name + "\033[0m";
            }
        }

        if (opt_l) {
            char type = n->isDirectory() ? 'd' : '-';
            (*state.out) << type << " " << std::setw(6) << n->size() << " " << display << "\n";
        } else {
            (*state.out) << display << "\n";
        }
    }
};