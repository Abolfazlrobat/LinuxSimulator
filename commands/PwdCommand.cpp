
#include "PwdCommand.h"

void PwdCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    if (!arguments.empty()) {
        context.getError() << "pwd: too many arguments\n";
        return;
    }

    context.getOutput()
        << context.getFileSystem().getCurrentPath()
        << '\n';
}
