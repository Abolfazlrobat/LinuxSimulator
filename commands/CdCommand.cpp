
#include "CdCommand.h"

void CdCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    FileSystem& fs = context.getFileSystem();

    if (arguments.size() > 1) {
        context.getError() << "cd: too many arguments\n";
        return;
    }

    if (arguments.empty() || arguments[0] == "~") {
        fs.setCurrentDirectory(fs.getHomeDirectory());
        return;
    }

    const std::string& path = arguments[0];

    Node* node = fs.resolvePath(path);

    if (node == nullptr) {
        context.getError()
            << "cd: " << path
            << ": No such file or directory\n";
        return;
    }

    if (!node->isDirectory()) {
        context.getError()
            << "cd: " << path
            << ": Not a directory\n";
        return;
    }

    fs.setCurrentDirectory(static_cast<Directory*>(node));
}
