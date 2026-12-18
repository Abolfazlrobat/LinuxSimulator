
#include "ExitCommand.h"
#include "../ShellError.h"

void ExitCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    if (!arguments.empty()) {
        throw ShellError("too many arguments");
    }

    context.requestExit();
}
