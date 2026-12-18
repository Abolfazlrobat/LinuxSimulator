
#ifndef LS_COMMAND_H
#define LS_COMMAND_H

#include "Command.h"

class LsCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) override;
};

#endif
