
#include "FileSystem.h"
#include "File.h"

#include <vector>
#include <string>
#include <memory>
#include <sstream>

FileSystem::FileSystem() {
    root = std::make_unique<Directory>("/");

    auto addDir = [](Directory* parent, const std::string& name) {
        auto dir = std::make_unique<Directory>(name);
        Directory* ptr = dir.get();
        parent->addChild(std::move(dir));
        return ptr;
    };

    auto addFile = [](Directory* parent,
                      const std::string& name,
                      const std::string& content = "") {
        parent->addChild(
            std::make_unique<File>(name, content)
        );
    };

    addDir(root.get(), "bin");
    Directory* etc = addDir(root.get(), "etc");
    Directory* home = addDir(root.get(), "home");

    Directory* rootUser = addDir(root.get(), "root");
    addDir(rootUser, "Downloads");

    addDir(root.get(), "tmp");

    Directory* usr = addDir(root.get(), "usr");
    addDir(usr, "bin");

    Directory* var = addDir(root.get(), "var");
    addDir(var, "log");

    addFile(etc, "fstab", "/dev/sda1 / ext4 defaults 0 1\n");
    addFile(etc, "hosts", "127.0.0.1 localhost\n");

    addFile(etc, "passwd",
            "root:x:0:0\n"
            "ali:x:1000:1000\n");

    Directory* ali = addDir(home, "ali");
    Directory* milad = addDir(home, "milad");
    Directory* reza = addDir(home, "reza");

    addDir(milad, "Downloads");
    addDir(reza, "Downloads");

    homeDirectory = ali;

    addFile(ali, ".bashrc", "# bashrc\n");

    addDir(ali, "Desktop");
    Directory* documents = addDir(ali, "Documents");
    addDir(ali, "Downloads");
    addDir(ali, "Pictures");

    Directory* lab = addDir(ali, "lab");

    addFile(documents, "main.cpp",
            "int main() {\n"
            "    return 0;\n"
            "}\n");

    addFile(documents, "notes.txt",
            "line 1\n"
            "line 2\n"
            "line 3\n");

    addFile(documents, "students.csv",
            "Name,Age,City\n"
            "Ali,20,Tehran\n"
            "Sara,22,Shiraz\n"
            "Amir,19,Tabriz\n");

    addFile(lab, ".hidden");
    addFile(lab, "Zed.txt");
    addFile(lab, "a.txt");
    addFile(lab, "ad12.py");
    addFile(lab, "b.txt");
    addFile(lab, "bg9x.py");
    addFile(lab, "main.cpp");
    addFile(lab, "name01.txt");
    addFile(lab, "name02.py");
    addFile(lab, "nameab.py");
    addFile(lab, "notes.txt");

    Directory* src = addDir(lab, "src");
    addFile(src, "x.py");

    currentDirectory = homeDirectory;
}

Directory* FileSystem::getRoot() const {
    return root.get();
}

Directory* FileSystem::getCurrentDirectory() const {
    return currentDirectory;
}

Directory* FileSystem::getHomeDirectory() const {
    return homeDirectory;
}

void FileSystem::setCurrentDirectory(Directory* directory) {
    if (directory == nullptr) {
        return;
    }

    Node* current = directory;

    while (current != nullptr && current != root.get()) {
        current = current->getParent();
    }

    if (current == root.get()) {
        currentDirectory = directory;
    }
}

Node* FileSystem::resolvePath(const std::string& path) const {
    if (path.empty()) {
        return currentDirectory;
    }

    Directory* start;

    if (path[0] == '/') {
        start = root.get();
    } else if (path == "~" || path.rfind("~/", 0) == 0) {
        start = homeDirectory;
    } else {
        start = currentDirectory;
    }

    if (path == "/") {
        return root.get();
    }

    if (path == "~") {
        return homeDirectory;
    }

    bool trailingSlash = path.back() == '/';

    std::string actualPath = path;

    if (path.rfind("~/", 0) == 0) {
        actualPath = path.substr(2);
    }

    std::stringstream ss(actualPath);
    std::string part;

    Node* current = start;

    while (std::getline(ss, part, '/')) {
        if (part.empty()) {
            continue;
        }

        if (!current->isDirectory()) {
            return nullptr;
        }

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
            return nullptr;
        }
    }

    if (trailingSlash && !current->isDirectory()) {
        return nullptr;
    }

    return current;
}

Directory* FileSystem::resolveDirectory(const std::string& path) const {
    Node* node = resolvePath(path);

    if (node == nullptr || !node->isDirectory()) {
        return nullptr;
    }

    return static_cast<Directory*>(node);
}

std::string FileSystem::getCurrentPath() const {
    std::vector<std::string> parts;
    Node* current = currentDirectory;

    while (current != nullptr && current->getParent() != nullptr) {
        parts.push_back(current->getName());
        current = current->getParent();
    }

    std::string result = "/";

    for (int i = static_cast<int>(parts.size()) - 1; i >= 0; --i) {
        result += parts[i];

        if (i > 0) {
            result += "/";
        }
    }

    return result;
}
