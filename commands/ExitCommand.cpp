
#include "ExitCommand.h"

void ExitCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    if (!arguments.empty()) {
        context.getError() << "exit: too many arguments\n";
        return;
    }

    context.requestExit();
}
