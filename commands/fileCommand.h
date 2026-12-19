#pragma once
#include "../command.h"

class FileCommand : public Command {
public:
    std::string name() const override { return "file"; }
    void execute(const ParsedLine& line, ShellState& state) override {
        if (line.args.empty()) throw std::runtime_error("missing operand");

        std::vector<Node*> nodes;
        for (const auto& arg : line.args) {
            try {
                nodes.push_back(resolve(arg, state));
            } catch (const std::exception& e) {
                throw std::runtime_error("cannot open '" + arg + "' (" + e.what() + ")");
            }
        }

        auto endsWith = [](const std::string& s, const std::string& suffix) {
            return s.size() >= suffix.size() &&
                   s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
        };

        for (size_t i = 0; i < line.args.size(); ++i) {
            Node* n = nodes[i];
            std::string type;
            if (n->isDirectory()) {
                type = "directory";
            } else if (n->getContent().empty()) {
                type = "empty";
            } else if (endsWith(n->getName(), ".cpp") || endsWith(n->getName(), ".h")) {
                type = "C++ source, ASCII text";
            } else {
                type = "ASCII text";
            }
            (*state.out) << line.args[i] << ": " << type << std::endl;
        }
    }
};