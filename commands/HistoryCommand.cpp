
#include "HistoryCommand.h"
#include "../ShellError.h"

#include <ostream>
#include <vector>
#include <string>

void HistoryCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    std::ostream& out = context.getOutput();

    if (!arguments.empty()) {
        throw ShellError("too many arguments");
    }

    const std::vector<std::string>& history =
        context.getCommandHistory();

    for (std::size_t i = 0; i < history.size(); ++i) {
        out << (i + 1) << "  "
            << history[i] << '\n';
    }
}
