
#ifndef CD_COMMAND_H
#define CD_COMMAND_H

#include "Command.h"

class CdCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) override;
};

#endif
