
#ifndef COMMAND_H
#define COMMAND_H

#include "Context.h"
#include <string>
#include <vector>

class Command {
public:
    virtual ~Command() = default;

    virtual void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) = 0;
};

#endif
