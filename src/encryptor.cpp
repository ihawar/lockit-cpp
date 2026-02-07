#include <string>
#include <stdexcept>
#include <aes.h>
#include <modes.h>
#include <filters.h>
#include <hex.h>
#include <sha.h>
#include <osrng.h>

using namespace CryptoPP;

namespace lockit
{
    std::string encrypt(
        const std::string &password,
        const std::string &msg)
    {
        // Hash password to get a 64bit key
        byte key[AES::DEFAULT_KEYLENGTH];
        SHA256 hash;
        hash.CalculateDigest(key, (byte *)password.data(), password.size());

        // Generate random IV
        AutoSeededRandomPool rng;
        byte iv[AES::BLOCKSIZE];
        rng.GenerateBlock(iv, sizeof(iv));

        // Encrypt with AES
        std::string ciphertext;
        try
        {
            CBC_Mode<AES>::Encryption enc;
            enc.SetKeyWithIV(key, sizeof(key), iv);

            StringSource ss(msg, true,
                            new StreamTransformationFilter(enc,
                                                           new HexEncoder(
                                                               new StringSink(ciphertext))));
        }
        catch (const std::exception &e)
        {
            throw std::runtime_error("Encrytion failed: " + std::string(e.what()));
        }

        std::string iv_hex;
        StringSource(iv, sizeof(iv), true,
                     new HexEncoder(new StringSink(iv_hex)));
        return iv_hex + ciphertext;
    }

    std::string decrypt(
        const std::string &password,
        const std::string &data)
    {
        // Hash password to get a 64bit key
        byte key[AES::DEFAULT_KEYLENGTH];
        SHA256 hash;
        hash.CalculateDigest(key, (byte *)password.data(), password.size());

        // get the IV
        if (data.size() < AES::BLOCKSIZE * 2)
        {
            throw std::runtime_error("Invalid encrypted data");
        }
        std::string iv_hex = data.substr(0, AES::BLOCKSIZE * 2);
        std::string ciphertext_hex = data.substr(AES::BLOCKSIZE * 2);
        // Ddecode IV
        byte iv[AES::BLOCKSIZE];
        StringSource(iv_hex, true,
                     new HexDecoder(
                         new ArraySink(iv, sizeof(iv))));

        // Decrypt
        std::string msg;
        try
        {
            CBC_Mode<AES>::Decryption dec;
            dec.SetKeyWithIV(key, sizeof(key), iv);
            StringSource ss(ciphertext_hex, true,
                            new HexDecoder(
                                new StreamTransformationFilter(dec,
                                                               new StringSink(msg))));
        }
        catch (const std::exception &e)
        {
            throw std::runtime_error("Decryption failed: " + std::string(e.what()));
        }

        return msg;
    }
}
