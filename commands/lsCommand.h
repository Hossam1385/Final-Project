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

        std::vector<std::string> args = line.args;
        if (args.empty()) args.push_back(".");

        std::vector<std::pair<std::string, Node*>> files;
        std::vector<std::pair<std::string, Node*>> dirs;

        for (const auto& arg : args) {
            try {
                Node* n = resolve(arg, state);
                if (n->type == NodeType::DIRECTORY) dirs.push_back({arg, n});
                else files.push_back({arg, n});
            } catch (const std::exception& e) {
                throw std::runtime_error("cannot access '" + arg + "': " + e.what());
            }
        }

        bool printed_something = false;

        for (const auto& f : files) {
            printItem(f.first, f.second, opt_l);
            printed_something = true;
        }

        for (const auto& d : dirs) {
            if (args.size() > 1) {
                if (printed_something) std::cout << "\n";
                std::cout << d.first << ":\n";
            }
            if (opt_a) {
                printItem(".", d.second, opt_l, true);
                printItem("..", d.second->parent ? d.second->parent : d.second, opt_l, true);
            }
            for (const auto& child : d.second->children) {
                if (!opt_a && child.first[0] == '.') continue;
                printItem(child.first, child.second.get(), opt_l, false);
            }
            printed_something = true;
        }
    }

private:
    void printItem(const std::string& name, Node* n, bool opt_l, bool is_dot = false) {
        if (opt_l) {
            char type = (n->type == NodeType::DIRECTORY) ? 'd' : '-';
            size_t size = (n->type == NodeType::DIRECTORY) ? 4096 : n->content.size();
            std::cout << type << " " << std::setw(6) << size << " " << name << "\n";
        } else {
            std::cout << name << "\n";
        }
    }
};