
#include "Node.h"

Node::Node(const std::string& name, Directory* parent)
    : name(name), parent(parent) {
}

Node::~Node() {
}

std::string Node::getName() const {
    return name;
}

Directory* Node::getParent() const {
    return parent;
}

void Node::setName(const std::string& newName) {
    name = newName;
}

void Node::setParent(Directory* newParent) {
    parent = newParent;
}
