#ifndef CLI_PARSER_H
#define CLI_PARSER_H
#include <string>
#include <optional>
namespace lockit
{
    struct CliOptions
    {
        std::string password;
        std::optional<std::string> message;
        std::optional<std::string> input_file;
        std::optional<std::string> output_file;
        bool decrypt_mode = false;
    };

    CliOptions parse(int argc, char *argv[]);

    void printHelp();
}
#endif