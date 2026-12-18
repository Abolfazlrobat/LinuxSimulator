
#ifndef FILE_H
#define FILE_H

#include "Node.h"

class File : public Node {
private:
    std::string content;

public:
    File(const std::string& name,
         const std::string& content = "",
         Directory* parent = nullptr);

    bool isDirectory() const override;

    std::size_t getSize() const override;

    std::string getContent() const;

    void setContent(const std::string& newContent);
};

#endif
