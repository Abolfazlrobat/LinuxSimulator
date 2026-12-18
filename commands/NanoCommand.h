
#ifndef NANO_COMMAND_H
#define NANO_COMMAND_H

#include "Command.h"

class NanoCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) override;
};

#endif
