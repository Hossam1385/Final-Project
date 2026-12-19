#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "node.h"
#include "FileSystem.h"

struct ShellState {
    Node* root = nullptr;
    Node* cwd = nullptr;
    Node* home = nullptr;
    bool running = true;
    FileSystem* fs = nullptr;
    std::istream* in = &std::cin;
    std::ostream* out = &std::cout;
    bool colorEnabled = false;
};

struct ParsedLine {
    std::string commandName;
    std::vector<char> options;
    std::vector<std::string> args;
};

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(const ParsedLine& line, ShellState& state) = 0;
    virtual std::string name() const = 0;

protected:
    bool hasOption(const ParsedLine& line, char opt) const;
    Node* resolve(const std::string& path, ShellState& state);
};