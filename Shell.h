
#ifndef SHELL_H
#define SHELL_H

#include "Context.h"
#include "commands/Command.h"

#include <iostream>
#include <map>
#include <memory>
#include <string>

class Shell {
private:
    FileSystem fileSystem;
    Context context;

    std::map<std::string, std::unique_ptr<Command>> commands;

    void registerCommands();
    std::string getPromptPath() const;

public:
    Shell(
        std::istream& input = std::cin,
        std::ostream& output = std::cout,
        std::ostream& error = std::cerr
    );

    void run();

    void addCommand(
        const std::string& name,
        std::unique_ptr<Command> command
    );
};

#endif
