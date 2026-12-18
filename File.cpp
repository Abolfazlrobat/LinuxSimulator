
#include "File.h"

File::File(const std::string& name,
           const std::string& content,
           Directory* parent)
    : Node(name, parent), content(content) {
}

bool File::isDirectory() const {
    return false;
}

std::size_t File::getSize() const {
    return content.size();
}

std::string File::getContent() const {
    return content;
}

void File::setContent(const std::string& newContent) {
    content = newContent;
}
