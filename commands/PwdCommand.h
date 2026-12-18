
#ifndef PWD_COMMAND_H
#define PWD_COMMAND_H

#include "Command.h"

class PwdCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) override;
};

#endif
