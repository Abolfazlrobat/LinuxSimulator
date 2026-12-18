
#include "MvCommand.h"
#include "../ShellError.h"

#include <memory>
#include <string>
#include <vector>
#include <ostream>
#include <istream>
#include <utility>

namespace {

enum class OverwriteMode {
    Ask,
    Force,
    NoOverwrite
};

bool hasTrailingSlash(const std::string& path) {
    return !path.empty() && path.back() == '/';
}

std::string cleanPath(std::string path) {
    while (path.size() > 1 && path.back() == '/') {
        path.pop_back();
    }

    return path;
}

std::string getLastPart(const std::string& path) {
    std::string cleaned = cleanPath(path);

    std::size_t slash = cleaned.find_last_of('/');

    if (slash == std::string::npos) {
        return cleaned;
    }

    return cleaned.substr(slash + 1);
}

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

    if (hasTrailingSlash(path) && !current->isDirectory()) {
        return "Not a directory";
    }

    return "";
}

bool isSpecialSource(const std::string& path) {
    std::string cleaned = cleanPath(path);

    if (cleaned == "/") {
        return true;
    }

    std::string last = getLastPart(cleaned);

    return last == "." || last == "..";
}

}

void MvCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    FileSystem& fs = context.getFileSystem();

    std::ostream& out = context.getOutput();
    std::istream& in = context.getInput();

    OverwriteMode mode = OverwriteMode::Force;
    bool verbose = false;

    std::vector<std::string> paths;
    bool readingOptions = true;

    for (const std::string& arg : arguments) {
        if (readingOptions && arg == "--") {
            readingOptions = false;
            continue;
        }

        if (readingOptions &&
            arg.size() > 1 && arg[0] == '-') {

            for (std::size_t i = 1; i < arg.size(); ++i) {
                switch (arg[i]) {
                case 'i':
                    mode = OverwriteMode::Ask;
                    break;

                case 'f':
                    mode = OverwriteMode::Force;
                    break;

                case 'n':
                    mode = OverwriteMode::NoOverwrite;
                    break;

                case 'v':
                    verbose = true;
                    break;

                default:
                    throw ShellError(
                        std::string("invalid option -- '") +
                        arg[i] + "'"
                    );
                }
            }
        }
        else {
            readingOptions = false;
            paths.push_back(arg);
        }
    }

    if (paths.empty()) {
        throw ShellError("missing file operand");
    }

    if (paths.size() == 1) {
        throw ShellError(
            "missing destination file operand after '" +
            paths[0] + "'"
        );
    }

    const std::string destination = paths.back();
    paths.pop_back();

    Node* destinationNode = fs.resolvePath(destination);

    if (hasTrailingSlash(destination) &&
        (destinationNode == nullptr ||
         !destinationNode->isDirectory())) {

        throw ShellError(
            "cannot move '" + paths[0] +
            "' to '" + destination +
            "': " + getPathError(fs, destination)
        );
    }

    Directory* destinationParent = nullptr;
    std::string destinationName;

    if (destinationNode != nullptr &&
        destinationNode->isDirectory()) {

        destinationParent =
            static_cast<Directory*>(destinationNode);
    }
    else {
        std::string cleaned = cleanPath(destination);
        destinationName = getLastPart(cleaned);

        std::size_t slash = cleaned.find_last_of('/');

        std::string parentPath;

        if (slash == std::string::npos) {
            parentPath = ".";
        }
        else if (slash == 0) {
            parentPath = "/";
        }
        else {
            parentPath = cleaned.substr(0, slash);
        }

        destinationParent = fs.resolveDirectory(parentPath);

        if (destinationParent == nullptr ||
            destinationName.empty() ||
            destinationName == "." ||
            destinationName == "..") {

            std::string reason =
                getPathError(fs, parentPath);

            if (reason.empty()) {
                Node* parentNode = fs.resolvePath(parentPath);

                if (parentNode != nullptr &&
                    !parentNode->isDirectory()) {
                    reason = "Not a directory";
                }
                else {
                    reason = "No such file or directory";
                }
            }

            throw ShellError(
                "cannot move '" + paths[0] +
                "' to '" + destination +
                "': " + reason
            );
        }
    }

    if (paths.size() > 1 &&
        (destinationNode == nullptr ||
         !destinationNode->isDirectory())) {

        throw ShellError(
            "target '" + destination +
            "' is not a directory"
        );
    }

    for (const std::string& sourcePath : paths) {
        Node* source = fs.resolvePath(sourcePath);

        if (source == nullptr) {
            throw ShellError(
                "cannot stat '" + sourcePath +
                "': " + getPathError(fs, sourcePath)
            );
        }

        if (hasTrailingSlash(sourcePath) &&
            !source->isDirectory()) {

            throw ShellError(
                "cannot stat '" + sourcePath +
                "': Not a directory"
            );
        }

        if (isSpecialSource(sourcePath) ||
            source->getParent() == nullptr) {

            throw ShellError(
                "cannot move '" + sourcePath +
                "' to '" + destination +
                "': Device or resource busy"
            );
        }

        Directory* sourceParent = source->getParent();
        Directory* targetParent = destinationParent;

        std::string targetName;

        if (destinationNode != nullptr &&
            destinationNode->isDirectory()) {

            targetName = source->getName();
        }
        else {
            targetName = destinationName;
        }

        std::string targetPath;

        if (destinationNode != nullptr &&
            destinationNode->isDirectory()) {

            targetPath = cleanPath(destination);

            if (targetPath != "/") {
                targetPath += "/";
            }

            targetPath += targetName;
        }
        else {
            targetPath = destination;
        }

        Node* existing = targetParent->findChild(targetName);

        if (existing == source) {
            throw ShellError(
                "'" + sourcePath + "' and '" +
                targetPath + "' are the same file"
            );
        }

        if (source->isDirectory()) {
            Directory* current = targetParent;

            while (current != nullptr) {
                if (current == source) {
                    throw ShellError(
                        "cannot move '" + sourcePath +
                        "' to a subdirectory of itself, '" +
                        targetPath + "'"
                    );
                }

                current = current->getParent();
            }
        }

        if (existing != nullptr) {
            if (source->isDirectory() &&
                !existing->isDirectory()) {

                throw ShellError(
                    "cannot overwrite non-directory '" +
                    targetPath + "' with directory '" +
                    sourcePath + "'"
                );
            }

            if (!source->isDirectory() &&
                existing->isDirectory()) {

                throw ShellError(
                    "cannot overwrite directory '" +
                    targetPath +
                    "' with non-directory"
                );
            }

            if (source->isDirectory() &&
                existing->isDirectory()) {

                throw ShellError(
                    "cannot move '" + sourcePath +
                    "' to '" + targetPath +
                    "': Directory not empty"
                );
            }

            if (mode == OverwriteMode::NoOverwrite) {
                continue;
            }

            if (mode == OverwriteMode::Ask) {
                out << "mv: overwrite '" << targetPath << "'?";

                std::string answer;

                if (!std::getline(in, answer) ||
                    answer.empty() ||
                    (answer[0] != 'y' && answer[0] != 'Y')) {
                    continue;
                }
            }
        }

        std::string oldName = source->getName();

        std::unique_ptr<Node> moving =
            sourceParent->removeChild(oldName);

        if (!moving) {
            throw ShellError(
                "cannot move '" + sourcePath +
                "' to '" + targetPath + "'"
            );
        }

        std::unique_ptr<Node> replaced;

        if (existing != nullptr) {
            replaced = targetParent->removeChild(targetName);

            if (!replaced) {
                moving->setName(oldName);
                sourceParent->addChild(std::move(moving));

                throw ShellError(
                    "cannot move '" + sourcePath +
                    "' to '" + targetPath + "'"
                );
            }
        }

        moving->setName(targetName);

        if (!targetParent->addChild(std::move(moving))) {
            throw ShellError(
                "cannot move '" + sourcePath +
                "' to '" + targetPath + "'"
            );
        }

        if (verbose) {
            out << "renamed '" << sourcePath
                << "' -> '" << targetPath << "'\n";
        }
    }
}
