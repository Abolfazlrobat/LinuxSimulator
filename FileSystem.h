
#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include "Directory.h"
#include <memory>
#include <string>

class FileSystem {
private:
    std::unique_ptr<Directory> root;
    Directory* currentDirectory;
    Directory* homeDirectory;

public:
    FileSystem();

    Directory* getRoot() const;
    Directory* getCurrentDirectory() const;
    Directory* getHomeDirectory() const;

    void setCurrentDirectory(Directory* directory);

    Node* resolvePath(const std::string& path) const;
    Directory* resolveDirectory(const std::string& path) const;

    std::string getCurrentPath() const;
};

#endif
