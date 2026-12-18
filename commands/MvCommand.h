
#ifndef MV_COMMAND_H
#define MV_COMMAND_H

#include "Command.h"

class MvCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) override;
};

#endif
