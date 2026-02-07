#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H
#include <string>
namespace lockit
{
    std::string readFile(const std::string &filepath);
    void writeFile(const std::string &filepath,
                   const std::string &content);
}

#endif
