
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

    Node* current = nullptr;

    // تعیین نقطه شروع مسیر
    if (!path.empty() && path[0] == '/') {
        current = fs.getRoot();
    }
    else if (path == "~" ||
             (path.size() >= 2 && path.substr(0, 2) == "~/")) {
        current = fs.getHomeDirectory();
    }
    else {
        current = fs.getCurrentDirectory();
    }

    std::size_t position = 0;

    // در مسیرهای absolute، اسلش ابتدایی را رد می‌کنیم.
    if (!path.empty() && path[0] == '/') {
        position = 1;
    }
    // در مسیرهای شروع‌شده با ~/، بخش ~ را رد می‌کنیم.
    else if (path.size() >= 2 && path.substr(0, 2) == "~/") {
        position = 2;
    }

    while (position <= path.size()) {
        std::size_t slash = path.find('/', position);

        std::string part;

        if (slash == std::string::npos) {
            part = path.substr(position);
            position = path.size() + 1;
        }
        else {
            part = path.substr(position, slash - position);
            position = slash + 1;
        }

        if (part.empty() || part == ".") {
            continue;
        }

        if (!current->isDirectory()) {
            throw ShellError(path + ": Not a directory");
        }

        if (part == "..") {
            Directory* directory =
                static_cast<Directory*>(current);

            if (directory->getParent() != nullptr) {
                current = directory->getParent();
            }

            continue;
        }

        Directory* directory =
            static_cast<Directory*>(current);

        Node* child = directory->findChild(part);

        if (child == nullptr) {
            throw ShellError(
                path + ": No such file or directory"
            );
        }

        current = child;
    }

    if (!current->isDirectory()) {
        throw ShellError(path + ": Not a directory");
    }

    fs.setCurrentDirectory(
        static_cast<Directory*>(current)
    );
}
