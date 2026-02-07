#include "lockit/cli_parser.hpp"
#include <iostream>

namespace lockit
{
    CliOptions parse(int argc, char *argv[])
    {
        if (argc < 3)
        {
            throw std::runtime_error("Invalid arguments.");
        }

        CliOptions opts;
        // 0 is the file name itself
        for (int i = 1; i < argc; i++)
        {
            std::string arg = argv[i];

            if (arg == "-p" && i + 1 < argc)
            {
                opts.password = argv[++i];
            }
            else if (arg == "-m" && i + 1 < argc)
            {
                opts.message = argv[++i];
            }
            else if (arg == "-f" && i + 1 < argc)
            {
                opts.input_file = argv[++i];
            }
            else if (arg == "-o" && i + 1 < argc)
            {
                opts.output_file = argv[++i];
            }
            else if (arg == "-d")
            {
                opts.decrypt_mode = true;
            }
        }

        if (opts.password.empty())
        {
            throw std::runtime_error("Password required (-p)");
        }

        if (!(opts.message.has_value() ||
              (opts.input_file.has_value() && opts.output_file.has_value())))
        {
            throw std::runtime_error("Provide either -m (message) or -f (file) and -o (file).");
        }

        return opts;
    }

    void printHelp()
    {
        std::cout << "Usage:\n"
                  << "  Encrypt message: lockit -p PASSWORD -m MESSAGE\n"
                  << "  Encrypt file:    lockit -p PASSWORD -f INPUT -o OUTPUT\n"
                  << "  Decrypt:         lockit -p PASSWORD -m ENCRYPTED -d\n"
                  << "  Decrypt file:    lockit -p PASSWORD -f INPUT -o OUTPUT -d\n";
    }

}
