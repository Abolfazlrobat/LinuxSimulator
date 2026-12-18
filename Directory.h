
#ifndef DIRECTORY_H
#define DIRECTORY_H

#include "Node.h"
#include <vector>
#include <memory>

class Directory : public Node {
private:
    std::vector<std::unique_ptr<Node>> children;

public:
    Directory(const std::string& name, Directory* parent = nullptr);

    bool isDirectory() const override;

    std::size_t getSize() const override;

    bool addChild(std::unique_ptr<Node> child);

    Node* findChild(const std::string& name) const;

    std::unique_ptr<Node> removeChild(const std::string& name);

    const std::vector<std::unique_ptr<Node>>& getChildren() const;
};

#endif
