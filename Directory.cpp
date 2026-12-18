
#include "Directory.h"

Directory::Directory(const std::string& name, Directory* parent)
    : Node(name, parent) {
}

bool Directory::isDirectory() const {
    return true;
}

std::size_t Directory::getSize() const {
    return 4096;
}

bool Directory::addChild(std::unique_ptr<Node> child) {
    if (!child || findChild(child->getName()) != nullptr) {
        return false;
    }

    child->setParent(this);
    children.push_back(std::move(child));

    return true;
}

Node* Directory::findChild(const std::string& name) const {
    for (const auto& child : children) {
        if (child->getName() == name) {
            return child.get();
        }
    }

    return nullptr;
}

std::unique_ptr<Node> Directory::removeChild(const std::string& name) {
    for (auto it = children.begin(); it != children.end(); ++it) {
        if ((*it)->getName() == name) {
            std::unique_ptr<Node> removed = std::move(*it);
            children.erase(it);
            removed->setParent(nullptr);

            return removed;
        }
    }

    return nullptr;
}

const std::vector<std::unique_ptr<Node>>& Directory::getChildren() const {
    return children;
}

