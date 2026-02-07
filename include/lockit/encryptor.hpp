#ifndef ENCRYPTRO_H
#define ENCRYPTRO_H

#include <string>

namespace lockit
{
    std::string encrypt(const std::string &password,
                        const std::string &msg);

    std::string decrypt(const std::string &password,
                        const std::string &data);
}
#endif
