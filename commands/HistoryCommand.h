
#ifndef HISTORY_COMMAND_H
#define HISTORY_COMMAND_H

#include "Command.h"

class HistoryCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) override;
};

#endif
