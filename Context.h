

#ifndef CONTEXT_H
#define CONTEXT_H

#include "FileSystem.h"

#include <iostream>
#include <string>
#include <vector>

class Context {
private:
    FileSystem& fileSystem;
    std::istream& input;
    std::ostream& output;
    std::ostream& error;
    bool exitRequested;

    std::vector<std::string> commandHistory;

public:
    Context(
        FileSystem& fs,
        std::istream& in,
        std::ostream& out,
        std::ostream& err
    );

    FileSystem& getFileSystem();
    std::istream& getInput();
    std::ostream& getOutput();
    std::ostream& getError();

    void addHistoryEntry(const std::string& command);
    const std::vector<std::string>& getCommandHistory() const;

    void requestExit();
    bool shouldExit() const;
};

#endif
