#include <iostream>
#include "lockit/encryptor.hpp"
#include "lockit/file_handler.hpp"

int main()
{
    auto inp = lockit::readFile("input.txt");
    auto data = lockit::encrypt("1234", inp);
    lockit::writeFile("output.txt", data);
}
