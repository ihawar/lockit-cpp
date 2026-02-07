#include <iostream>
#include "lockit/encryptor.hpp"

int main()
{
    std::cout << lockit::encrypt("1234", "Hello World") << '\n';
}
