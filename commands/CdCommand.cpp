
#include "CdCommand.h"
#include "../ShellError.h"

void CdCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    FileSystem& fs = context.getFileSystem();

    if (arguments.size() > 1) {
        throw ShellError("too many arguments");
    }

    if (arguments.empty() || arguments[0] == "~") {
        fs.setCurrentDirectory(fs.getHomeDirectory());
        return;
    }

    const std::string& path = arguments[0];

    Node* node = fs.resolvePath(path);

    if (node == nullptr) {
        throw ShellError(
            path + ": No such file or directory"
        );
    }

    if (!node->isDirectory()) {
        throw ShellError(
            path + ": Not a directory"
        );
    }

    fs.setCurrentDirectory(static_cast<Directory*>(node));
}
