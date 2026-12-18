
#include "LsCommand.h"
#include "../ShellError.h"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <vector>
#include <string>
#include <ostream>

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

    std::stringstream stream(actualPath);
    std::string part;
    Node* current = start;

    while (std::getline(stream, part, '/')) {

        // قبل از پردازش هر بخش، بخش قبلی باید پوشه باشد.
        if (!current->isDirectory()) {
            return "Not a directory";
        }

        if (part.empty() || part == ".") {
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

void printNode(
    std::ostream& out,
    Node* node,
    const std::string& displayName,
    bool longFormat
) {
    if (longFormat) {
        out << (node->isDirectory() ? "d " : "- ")
            << std::setw(6) << node->getSize()
            << " " << displayName << '\n';
    }
    else {
        out << displayName << '\n';
    }
}

}

void LsCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    FileSystem& fs = context.getFileSystem();
    std::ostream& out = context.getOutput();

    bool longFormat = false;
    bool showAll = false;
    bool optionsEnded = false;

    std::vector<std::string> paths;

    // پردازش گزینه‌ها
    for (const std::string& arg : arguments) {

        if (!optionsEnded && arg == "--") {
            optionsEnded = true;
            continue;
        }

        if (!optionsEnded &&
            arg.size() > 1 &&
            arg[0] == '-') {

            for (std::size_t i = 1; i < arg.size(); ++i) {

                if (arg[i] == 'l') {
                    longFormat = true;
                }
                else if (arg[i] == 'a') {
                    showAll = true;
                }
                else {
                    throw ShellError(
                        std::string("invalid option -- '") +
                        arg[i] + "'"
                    );
                }
            }
        }
        else {
            paths.push_back(arg);
        }
    }

    if (paths.empty()) {
        paths.push_back(".");
    }

    struct Entry {
        std::string path;
        Node* node;
    };

    std::vector<Entry> files;
    std::vector<Entry> directories;

    // ابتدا تمام مسیرها را اعتبارسنجی می‌کنیم.
    for (const std::string& path : paths) {

        Node* node = fs.resolvePath(path);

        if (node == nullptr ||
            (!path.empty() &&
             path.back() == '/' &&
             !node->isDirectory())) {

            throw ShellError(
                "cannot access '" + path +
                "': " + getPathError(fs, path)
            );
        }

        if (node->isDirectory()) {
            directories.push_back({path, node});
        }
        else {
            files.push_back({path, node});
        }
    }

    bool printedSomething = false;

    // ابتدا فایل‌ها چاپ می‌شوند.
    for (const Entry& entry : files) {
        printNode(out, entry.node, entry.path, longFormat);
        printedSomething = true;
    }

    // سپس پوشه‌ها چاپ می‌شوند.
    for (const Entry& entry : directories) {

        if (paths.size() > 1) {

            if (printedSomething) {
                out << '\n';
            }

            out << entry.path << ":\n";
        }

        Directory* directory =
            static_cast<Directory*>(entry.node);

        if (showAll) {

            printNode(
                out,
                directory,
                ".",
                longFormat
            );

            Node* parent = directory->getParent();

            if (parent == nullptr) {
                parent = directory;
            }

            printNode(
                out,
                parent,
                "..",
                longFormat
            );
        }

        std::vector<Node*> items;

        for (const auto& child : directory->getChildren()) {

            if (!showAll &&
                !child->getName().empty() &&
                child->getName()[0] == '.') {
                continue;
            }

            items.push_back(child.get());
        }

        std::sort(
            items.begin(),
            items.end(),
            [](Node* a, Node* b) {
                return a->getName() < b->getName();
            }
        );

        for (Node* item : items) {
            printNode(
                out,
                item,
                item->getName(),
                longFormat
            );
        }

        printedSomething = true;
    }
}
