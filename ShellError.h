
#ifndef SHELL_ERROR_H
#define SHELL_ERROR_H

#include <stdexcept>
#include <string>

class ShellError : public std::runtime_error {
public:
    explicit ShellError(const std::string& message)
        : std::runtime_error(message) {
    }
};

#endif
