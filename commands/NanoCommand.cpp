
#include "NanoCommand.h"
#include "File.h"
#include "../ShellError.h"

#include <memory>
#include <string>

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
    } else if (path == "~" || path.rfind("~/", 0) == 0) {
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

        if (!current->isDirectory()) {
            return "Not a directory";
        }

        Directory* directory =
            static_cast<Directory*>(current);

        current = directory->findChild(part);

        if (current == nullptr) {
            return "No such file or directory";
        }
    }

    if (!actualPath.empty() &&
        actualPath.back() == '/' &&
        !current->isDirectory()) {
        return "Not a directory";
    }

    return "";
}

}

void NanoCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    FileSystem& fs = context.getFileSystem();

    std::istream& in = context.getInput();
    std::ostream& out = context.getOutput();

    if (arguments.empty()) {
        throw ShellError("missing file operand");
    }

    if (arguments.size() > 1) {
        throw ShellError("too many arguments");
    }

    const std::string path = arguments[0];

    Node* node = fs.resolvePath(path);

    File* file = nullptr;
    Directory* parent = nullptr;
    std::string fileName;

    if (node != nullptr) {
        if (node->isDirectory()) {
            throw ShellError(
                path + ": Is a directory"
            );
        }

        file = static_cast<File*>(node);

    } else {
        // A path ending with '/' cannot be used as a new file.
        if (!path.empty() && path.back() == '/') {
            std::string reason = getPathError(fs, path);

            if (reason.empty()) {
                reason = "Is a directory";
            }

            throw ShellError(path + ": " + reason);
        }

        std::string cleaned = path;

        while (cleaned.size() > 1 &&
               cleaned.back() == '/') {
            cleaned.pop_back();
        }

        std::size_t slash = cleaned.find_last_of('/');

        std::string parentPath;

        if (slash == std::string::npos) {
            parentPath = ".";
            fileName = cleaned;
        } else {
            parentPath = (slash == 0)
                ? "/"
                : cleaned.substr(0, slash);

            fileName = cleaned.substr(slash + 1);
        }

        parent = fs.resolveDirectory(parentPath);

        if (parent == nullptr || fileName.empty()) {
            std::string reason =
                getPathError(fs, parentPath);

            if (reason.empty()) {
                reason = "No such file or directory";
            }

            throw ShellError(
                path + ": " + reason
            );
        }
    }

    // Preserve existing content.
    std::string newContent;

    if (file != nullptr) {
        newContent = file->getContent();
    }

    std::string line;
    bool save = false;

    while (std::getline(in, line)) {
        if (line == ":wq") {
            save = true;
            break;
        }

        if (line == ":q") {
            return;
        }

        newContent += line;
        newContent += '\n';
    }

    // EOF exits without saving.
    if (!save) {
        return;
    }

    if (file != nullptr) {
        file->setContent(newContent);
    } else {
        auto newFile = std::make_unique<File>(
            fileName,
            newContent
        );

        if (!parent->addChild(std::move(newFile))) {
            throw ShellError(
                path + ": cannot create file"
            );
        }
    }

    out << "[nano] saved '" << path
        << "' (" << newContent.size()
        << " bytes)\n";
}
