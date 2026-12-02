// Shell.cpp
#include "Shell.h"
#include <iostream>
#include <sstream>
#include <algorithm>

// هدرهای دستورات
#include "commands/pwdCommand.h"
#include "commands/cdCommand.h"
#include "commands/lsCommand.h"
#include "commands/fileCommand.h"
#include "commands/mvCommand.h"
#include "commands/nanoCommand.h"
#include "commands/exitCommand.h"

Shell::Shell() {
    state.root = fs.getRoot();
    state.home = fs.getHome();
    state.cwd = fs.getHome(); // start at /home/ali
    state.running = true;

    // ثبت دستورات در نقشه
    commands["pwd"] = std::make_unique<PwdCommand>();
    commands["cd"] = std::make_unique<CdCommand>();
    commands["ls"] = std::make_unique<LsCommand>();
    commands["file"] = std::make_unique<FileCommand>();
    commands["mv"] = std::make_unique<MvCommand>();
    commands["nano"] = std::make_unique<NanoCommand>();
    commands["exit"] = std::make_unique<ExitCommand>();
}

std::string Shell::getPrompt() const {
    std::string path = fs.getDisplayPath(state.cwd);
    return "ali@linux-sim:" + path + "$ ";
}

void Shell::run() {
    std::string line;
    while (state.running) {
        std::cout << getPrompt() << std::flush;
        if (!std::getline(std::cin, line)) {
            break; // EOF
        }

        if (line.empty()) continue;

        try {
            ParsedLine parsed = parse(line);
            if (parsed.commandName.empty()) continue;

            auto it = commands.find(parsed.commandName);
            if (it == commands.end()) {
                throw std::runtime_error("bash: " + parsed.commandName + ": command not found");
            }

            it->second->execute(parsed, state);
        } catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }
}

std::vector<std::string> Shell::tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char c : line) {
        if (c == ' ' || c == '\t') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (!current.empty()) tokens.push_back(current);
    return tokens;
}

ParsedLine Shell::parse(const std::string& line) {
    ParsedLine result;
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) return result;

    result.commandName = tokens[0];

    for (size_t i = 1; i < tokens.size(); ++i) {
        std::string token = tokens[i];
        
        if (token == "~") {
            token = "/home/ali";
        } else if (token.find("~/") == 0) {
            token = "/home/ali" + token.substr(1);
        }

        // جدا کردن گزینه‌ها
        if (token.length() > 1 && token[0] == '-') {
            for (size_t j = 1; j < token.length(); ++j) {
                result.options.push_back(token[j]);
            }
        } else {
            result.args.push_back(token);
        }
    }
    
    return result;
}