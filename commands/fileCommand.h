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

        for (size_t i = 0; i < line.args.size(); ++i) {
            Node* n = nodes[i];
            std::string type;
            if (n->type == NodeType::DIRECTORY) {
                type = "directory";
            } else if (n->content.empty()) {
                type = "empty";
            } else if (n->name.size() >= 4 && (n->name.substr(n->name.size()-4) == ".cpp" || n->name.substr(n->name.size()-2) == ".h")) {
                type = "C++ source, ASCII text";
            } else {
                type = "ASCII text";
            }
            std::cout << line.args[i] << ": " << type << std::endl;
        }
    }
};