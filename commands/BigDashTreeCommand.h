
#ifndef BIG_DASH_TREE_COMMAND_H
#define BIG_DASH_TREE_COMMAND_H

#include "Command.h"

class BigDashTreeCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) override;
};

#endif
