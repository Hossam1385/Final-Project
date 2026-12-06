#include "command.h"
#include <algorithm>
#include "FileSystem.h"

bool Command::hasOption(const ParsedLine& line, char opt) const {
    return std::find(line.options.begin(), line.options.end(), opt) != line.options.end();
}

Node* Command::resolve(const std::string& path, ShellState& state) {
    if (state.fs == nullptr) {
        throw std::runtime_error("FileSystem is not initialized in ShellState");
    }
    return state.fs->resolve(path, state.cwd);
}