#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include "FileSystem.h"
#include "commands/command.h"

class Shell {
private:
    FileSystem fs;
    ShellState state;
    
    std::map<std::string, std::unique_ptr<Command>> commands;

    std::string getPrompt() const;
    std::vector<std::string> tokenize(const std::string& line);
    std::vector<std::string> expandWildcards(const std::vector<std::string>& args);
    
    ParsedLine parse(const std::string& line);

public:
    Shell();
    void run();
};