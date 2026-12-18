
#include "BigDashTreeCommand.h"

#include <algorithm>
#include <string>
#include <vector>

namespace {

void printTree(
    std::ostream& out,
    Directory* directory,
    const std::string& prefix
) {
    std::vector<Node*> children;

    for (const auto& child : directory->getChildren()) {
        children.push_back(child.get());
    }

    std::sort(
        children.begin(),
        children.end(),
        [](Node* a, Node* b) {
            return a->getName() < b->getName();
        }
    );

    for (std::size_t i = 0; i < children.size(); ++i) {
        Node* node = children[i];

        bool last = (i == children.size() - 1);

        out << prefix
            << (last ? "└── " : "├── ")
            << node->getName() << '\n';

        if (node->isDirectory()) {
            Directory* subDirectory =
                static_cast<Directory*>(node);

            printTree(
                out,
                subDirectory,
                prefix + (last ? "    " : "│   ")
            );
        }
    }
}

}

void BigDashTreeCommand::execute(
    Context& context,
    const std::vector<std::string>& arguments
) {
    FileSystem& fs = context.getFileSystem();

    std::ostream& out = context.getOutput();
    std::ostream& err = context.getError();

    if (arguments.size() > 1) {
        err << "tree: too many arguments\n";
        return;
    }

    std::string path =
        arguments.empty() ? "." : arguments[0];

    Node* node = fs.resolvePath(path);

    if (node == nullptr) {
        err << "tree: '" << path
            << "': No such file or directory\n";
        return;
    }

    if (!node->isDirectory()) {
        err << "tree: '" << path
            << "': Not a directory\n";
        return;
    }

    out << path << '\n';

    printTree(
        out,
        static_cast<Directory*>(node),
        ""
    );
}
