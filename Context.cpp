
#include "Context.h"

Context::Context(
    FileSystem& fs,
    std::istream& in,
    std::ostream& out,
    std::ostream& err
)
    : fileSystem(fs),
      input(in),
      output(out),
      error(err),
      exitRequested(false),
      commandHistory() {
}

FileSystem& Context::getFileSystem() {
    return fileSystem;
}

std::istream& Context::getInput() {
    return input;
}

std::ostream& Context::getOutput() {
    return output;
}

std::ostream& Context::getError() {
    return error;
}

void Context::addHistoryEntry(const std::string& command) {
    commandHistory.push_back(command);
}

const std::vector<std::string>& Context::getCommandHistory() const {
    return commandHistory;
}

void Context::requestExit() {
    exitRequested = true;
}

bool Context::shouldExit() const {
    return exitRequested;
}
