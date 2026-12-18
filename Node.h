
#ifndef NODE_H
#define NODE_H

#include <string>
#include <cstddef>

class Directory;

class Node {
protected:
    std::string name;
    Directory* parent;

public:
    Node(const std::string& name, Directory* parent = nullptr);

    virtual ~Node();

    std::string getName() const;
    Directory* getParent() const;

    void setName(const std::string& newName);
    void setParent(Directory* newParent);

    virtual bool isDirectory() const = 0;
    virtual std::size_t getSize() const = 0;
};

#endif
