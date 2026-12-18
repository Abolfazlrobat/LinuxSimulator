
#include "Shell.h"
#include "ShellError.h"

#include "commands/PwdCommand.h"
#include "commands/CdCommand.h"
#include "commands/LsCommand.h"
#include "commands/FileCommand.h"
#include "commands/MvCommand.h"
#include "commands/NanoCommand.h"
#include "commands/ExitCommand.h"
#include "commands/BigDashTreeCommand.h"
#include "commands/HistoryCommand.h"

#include <sstream>
#include <vector>
#include <algorithm>
#include <string>
#include <exception>
#include <functional>

namespace {

bool hasWildcard(const std::string& pattern) {
    return pattern.find_first_of("*?[") != std::string::npos;
}

bool matchPattern(
    const std::string& pattern,
    const std::string& name
) {
    std::vector<std::vector<int>> memo(
        pattern.size() + 1,
        std::vector<int>(name.size() + 1, -1)
    );

    std::function<bool(std::size_t, std::size_t)> match =
        [&](std::size_t p, std::size_t n) -> bool {

        int& cached = memo[p][n];

        if (cached != -1) {
            return cached == 1;
        }

        bool result = false;

        if (p == pattern.size()) {
            result = (n == name.size());

        } else if (pattern[p] == '*') {
            result = match(p + 1, n) ||
                (n < name.size() && match(p, n + 1));

        } else if (n < name.size()) {

            if (pattern[p] == '?') {
                result = match(p + 1, n + 1);

            } else if (pattern[p] == '[') {
                std::size_t end =
                    pattern.find(']', p + 1);

                if (end != std::string::npos) {
                    bool negate = false;
                    std::size_t start = p + 1;

                    if (start < end && pattern[start] == '!') {
                        negate = true;
                        ++start;
                    }

                    bool found = false;

                    for (std::size_t i = start; i < end; ++i) {
                        if (pattern[i] == name[n]) {
                            found = true;
                            break;
                        }
                    }

                    if (found != negate) {
                        result = match(end + 1, n + 1);
                    }

                } else {
                    result = pattern[p] == name[n] &&
                        match(p + 1, n + 1);
                }

            } else {
                result = pattern[p] == name[n] &&
                    match(p + 1, n + 1);
            }
        }

        cached = result ? 1 : 0;
        return result;
    };

    return match(0, 0);
}

std::vector<std::string> expandWildcard(
    FileSystem& fs,
    const std::string& argument
) {
    std::vector<std::string> result;

    std::size_t slash = argument.find_last_of('/');

    std::string directoryPath;
    std::string pattern;
    std::string prefix;

    if (slash == std::string::npos) {
        directoryPath = ".";
        pattern = argument;
    } else {
        directoryPath = (slash == 0)
            ? "/"
            : argument.substr(0, slash);

        pattern = argument.substr(slash + 1);
        prefix = argument.substr(0, slash + 1);
    }

    Directory* directory =
        fs.resolveDirectory(directoryPath);

    if (directory == nullptr) {
        result.push_back(argument);
        return result;
    }

    for (const auto& child : directory->getChildren()) {
        const std::string& name = child->getName();

        if (!pattern.empty() &&
            pattern[0] != '.' &&
            !name.empty() &&
            name[0] == '.') {
            continue;
        }

        if (matchPattern(pattern, name)) {
            result.push_back(prefix + name);
        }
    }

    std::sort(result.begin(), result.end());

    if (result.empty()) {
        result.push_back(argument);
    }

    return result;
}

}

Shell::Shell(
    std::istream& input,
    std::ostream& output,
    std::ostream& error
)
    : fileSystem(),
      context(fileSystem, input, output, error) {

    registerCommands();
}

void Shell::registerCommands() {
    addCommand("pwd", std::make_unique<PwdCommand>());
    addCommand("cd", std::make_unique<CdCommand>());
    addCommand("ls", std::make_unique<LsCommand>());
    addCommand("file", std::make_unique<FileCommand>());
    addCommand("mv", std::make_unique<MvCommand>());
    addCommand("nano", std::make_unique<NanoCommand>());
    addCommand("exit", std::make_unique<ExitCommand>());
    addCommand("tree", std::make_unique<BigDashTreeCommand>());
    addCommand("history", std::make_unique<HistoryCommand>());
}

void Shell::addCommand(
    const std::string& name,
    std::unique_ptr<Command> command
) {
    commands[name] = std::move(command);
}

std::string Shell::getPromptPath() const {
    std::string path = fileSystem.getCurrentPath();

    if (path == "/home/ali") {
        return "~";
    }

    if (path.rfind("/home/ali/", 0) == 0) {
        return "~" + path.substr(9);
    }

    return path;
}

void Shell::run() {
    std::istream& in = context.getInput();
    std::ostream& out = context.getOutput();
    std::ostream& err = context.getError();

    std::string line;

    while (!context.shouldExit()) {
        out << "ali@linux-sim:"
            << getPromptPath() << "$ ";

        if (!std::getline(in, line)) {
            break;
        }

        if (line.find_first_not_of(" \t\r\n") !=
            std::string::npos) {
            context.addHistoryEntry(line);
        }

        std::istringstream stream(line);
        std::string commandName;
        std::vector<std::string> arguments;

        if (!(stream >> commandName)) {
            continue;
        }

        std::string argument;

        while (stream >> argument) {
            if (argument == "~") {
                argument = "/home/ali";
            } else if (argument.rfind("~/", 0) == 0) {
                argument = "/home/ali" + argument.substr(1);
            }

            if (hasWildcard(argument)) {
                std::vector<std::string> expanded =
                    expandWildcard(fileSystem, argument);

                arguments.insert(
                    arguments.end(),
                    expanded.begin(),
                    expanded.end()
                );

            } else {
                arguments.push_back(argument);
            }
        }

        auto it = commands.find(commandName);

        if (it == commands.end()) {
            err << "bash: " << commandName
                << ": command not found\n";
            continue;
        }

        try {
            it->second->execute(context, arguments);

        } catch (const std::exception& e) {
            err << commandName << ": "
                << e.what() << '\n';
        }
    }
}
