
#include "FileCommand.h"
#include "../ShellError.h"

#include <string>
#include <vector>

namespace {

std::string getPathError(
    FileSystem& fs,
    const std::string& path
) {
    if (path.empty()) {
        return "No such file or directory";
    }

    Directory* start = fs.getCurrentDirectory();
    std::string actualPath = path;

    if (path[0] == '/') {
        start = fs.getRoot();
    }
    else if (path == "~" || path.rfind("~/", 0) == 0) {
        start = fs.getHomeDirectory();

        if (path == "~") {
            return "";
        }

        actualPath = path.substr(2);
    }

    Node* current = start;
    std::size_t position = 0;

    while (position < actualPath.size()) {
        while (position < actualPath.size() &&
               actualPath[position] == '/') {
            ++position;
        }

        if (position == actualPath.size()) {
            break;
        }

        // اگر بخش قبلی مسیر فایل باشد،
        // ادامه دادن مسیر مجاز نیست.
        if (!current->isDirectory()) {
            return "Not a directory";
        }

        std::size_t end = actualPath.find('/', position);

        if (end == std::string::npos) {
            end = actualPath.size();
        }

        std::string part =
            actualPath.substr(position, end - position);

        position = end;

        if (part == ".") {
            continue;
        }

        if (part == "..") {
            if (current->getParent() != nullptr) {
                current = current->getParent();
            }

            continue;
        }

        Directory* directory =
            static_cast<Directory*>(current);

        current = directory->findChild(part);

        if (current == nullptr) {
            return "No such file or directory";
        }
    }

    if (path.back() == '/' && !current->isDirectory()) {
        return "Not a directory";
    }

    return "";
}

std::string getFileType(Node* node) {
    if (node->isDirectory()) {
        return "directory";
    }

    if (node->getSize() == 0) {
        return "empty";
    }

    const std::string name = node->getName();

    if (name.size() >= 4 &&
        name.substr(name.size() - 4) == ".cpp") {
        return "C++ source, ASCII text";
    }

    if (name.size() >= 2 &&
        name.substr(name.size() - 2) == ".h") {
        return "C++ source, ASCII text";
    }

    return "ASCII text";
}

}

void FileCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    FileSystem& fs = context.getFileSystem();

    if (arguments.empty()) {
        throw ShellError("missing operand");
    }

    std::vector<Node*> nodes;

    // ابتدا تمام مسیرها را بررسی می‌کنیم.
    for (const std::string& path : arguments) {
        Node* node = fs.resolvePath(path);

        if (node == nullptr) {
            throw ShellError(
                "cannot open '" + path +
                "' (" + getPathError(fs, path) + ")"
            );
        }

        nodes.push_back(node);
    }

    // فقط وقتی همه مسیرها معتبر باشند خروجی چاپ می‌شود.
    for (std::size_t i = 0; i < arguments.size(); ++i) {
        context.getOutput()
            << arguments[i] << ": "
            << getFileType(nodes[i])
            << '\n';
    }
}
