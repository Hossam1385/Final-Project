#include "Shell.h"
#include <iostream>
#include <sstream>
#include <algorithm>

#include "commands/pwdCommand.h"
#include "commands/cdCommand.h"
#include "commands/lsCommand.h"
#include "commands/fileCommand.h"
#include "commands/mvCommand.h"
#include "commands/nanoCommand.h"
#include "commands/exitCommand.h"

namespace {

bool globMatch(const std::string& pattern, const std::string& name) {
    size_t p = 0, s = 0;
    while (p < pattern.size()) {
        char c = pattern[p];
        if (c == '*') {
            while (p < pattern.size() && pattern[p] == '*') ++p;
            if (p == pattern.size()) return true;
            for (size_t i = s; i <= name.size(); ++i) {
                if (globMatch(pattern.substr(p), name.substr(i))) return true;
            }
            return false;
        } else if (c == '?') {
            if (s >= name.size()) return false;
            ++p; ++s;
        } else if (c == '[') {
            if (s >= name.size()) return false;
            size_t close = pattern.find(']', p + 1);
            if (close == std::string::npos) {
                if (name[s] != '[') return false;
                ++p; ++s;
                continue;
            }
            bool negate = (p + 1 < close && (pattern[p + 1] == '!' || pattern[p + 1] == '^'));
            size_t start = p + 1 + (negate ? 1 : 0);
            bool matched = false;
            char ch = name[s];
            for (size_t i = start; i < close; ++i) {
                if (i + 2 < close && pattern[i + 1] == '-') {
                    if (ch >= pattern[i] && ch <= pattern[i + 2]) matched = true;
                    i += 2;
                } else {
                    if (ch == pattern[i]) matched = true;
                }
            }
            if (negate) matched = !matched;
            if (!matched) return false;
            p = close + 1;
            ++s;
        } else {
            if (s >= name.size() || name[s] != c) return false;
            ++p; ++s;
        }
    }
    return s == name.size();
}

bool containsWildcard(const std::string& str) {
    return str.find('*') != std::string::npos ||
           str.find('?') != std::string::npos ||
           str.find('[') != std::string::npos;
}

} // namespace

Shell::Shell() {
    state.root = fs.getRoot();
    state.home = fs.getHome();
    state.cwd = fs.getHome();
    state.running = true;
    state.fs = &fs;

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
            break;
        }

        if (line.empty()) continue;

        try {
            ParsedLine parsed = parse(line);
            if (parsed.commandName.empty()) continue;

            parsed.args = expandWildcards(parsed.args);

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

std::vector<std::string> Shell::expandWildcards(const std::vector<std::string>& args) {
    std::vector<std::string> result;

    for (const auto& arg : args) {
        if (!containsWildcard(arg)) {
            result.push_back(arg);
            continue;
        }

        std::string dirPart = ".";
        std::string patPart = arg;
        bool hasSlash = false;
        std::string prefix;

        size_t slash = arg.find_last_of('/');
        if (slash != std::string::npos) {
            hasSlash = true;
            if (slash == 0) {
                dirPart = "/";
                prefix = "";
            } else {
                dirPart = arg.substr(0, slash);
                prefix = dirPart + "/";
            }
            patPart = arg.substr(slash + 1);
        }

        Node* dirNode = nullptr;
        try {
            dirNode = state.fs->resolve(dirPart, state.cwd);
        } catch (...) {
            result.push_back(arg);
            continue;
        }

        if (!dirNode || dirNode->type != NodeType::DIRECTORY) {
            result.push_back(arg);
            continue;
        }

        std::vector<std::string> matches;
        for (const auto& child : dirNode->children) {
            const std::string& name = child.first;
            if (name.empty()) continue;
            if (name[0] == '.' && (patPart.empty() || patPart[0] != '.')) continue;
            if (globMatch(patPart, name)) {
                matches.push_back(hasSlash ? prefix + name : name);
            }
        }

        std::sort(matches.begin(), matches.end());

        if (matches.empty()) {
            result.push_back(arg);
        } else {
            for (const auto& m : matches) result.push_back(m);
        }
    }

    return result;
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