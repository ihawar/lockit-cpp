#include <iostream>
#include <stdexcept>
#include "lockit/encryptor.hpp"
#include "lockit/file_handler.hpp"
#include "lockit/cli_parser.hpp"

using namespace lockit;
int main(int argc, char *argv[])
{
    // show help
    if (argc > 1 && std::string(argv[1]) == "-h")
    {
        printHelp();
        return 0;
    }
    try
    {
        auto options = parse(argc, argv);
        // message mode
        if (options.message.has_value())
        {
            std::string msg;
            if (options.decrypt_mode)
            {
                msg = decrypt(options.password, options.message.value());
            }
            else
            {
                msg = encrypt(options.password, options.message.value());
            }
            std::cout << msg << '\n';
            return 0;
        }
        // file mode
        if (options.input_file.has_value() && options.output_file.has_value())
        {
            std::string msg;
            std::string fileContent = readFile(options.input_file.value());
            if (options.decrypt_mode)
            {
                msg = decrypt(options.password, fileContent);
            }
            else
            {
                msg = encrypt(options.password, fileContent);
            }
            writeFile(options.output_file.value(), msg);
            std::cout << "Result saved to \"" << options.output_file.value() << "\"\n";
        }
        else
        {
            throw std::runtime_error("Invalid arguments.");
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
