
#ifndef FILE_COMMAND_H
#define FILE_COMMAND_H

#include "Command.h"

class FileCommand : public Command {
public:
    void execute(
        Context& context,
        const std::vector<std::string>& arguments
    ) override;
};

#endif
