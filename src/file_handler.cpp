#include "lockit/file_handler.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace lockit
{
    std::string readFile(const std::string &filepath)
    {
        // open the file
        std::ifstream file(filepath, std::ios::binary);
        if (!file)
        {
            throw std::runtime_error("Couldn't open file: " + filepath);
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    void writeFile(const std::string &filepath,
                   const std::string &content)
    {
        // open the file
        std::ofstream file(filepath, std::ios::binary);
        if (!file)
        {
            throw std::runtime_error("Couldn't open file: " + filepath);
        }

        file << content;
    }
}
