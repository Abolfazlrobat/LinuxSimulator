

#include "PwdCommand.h"
#include "../ShellError.h"

void PwdCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    if (!arguments.empty()) {
        throw ShellError("too many arguments");
    }

    context.getOutput()
        << context.getFileSystem().getCurrentPath()
        << '\n';
}
