#include "hasher.hpp"

#include <openssl/evp.h>

#include <array>
#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>

bool sha256_file(
    const std::filesystem::path& file_path,
    std::string& hash,
    std::string& error_message
) {
    std::ifstream input(file_path, std::ios::binary);

    if (!input) {
        error_message = "Unable to open file: " + file_path.string();
        return false;
    }

    using ContextPtr = std::unique_ptr<
        EVP_MD_CTX,
        decltype(&EVP_MD_CTX_free)
    >;

    ContextPtr context(EVP_MD_CTX_new(), EVP_MD_CTX_free);

    if (!context) {
        error_message = "Failed to create hash context";
        return false;
    }

    if (EVP_DigestInit_ex(context.get(), EVP_sha256(), nullptr) != 1) {
        error_message = "SHA-256 initialization failed";
        return false;
    }

    std::array<char, 8192> buffer{};

    while (input) {
        input.read(buffer.data(), buffer.size());

        std::streamsize bytes_read = input.gcount();

        if (bytes_read > 0) {
            if (EVP_DigestUpdate(
                    context.get(),
                    buffer.data(),
                    static_cast<size_t>(bytes_read)
                ) != 1) {
                error_message = "Hash update failed";
                return false;
            }
        }
    }

    if (input.bad()) {
        error_message = "Error while reading file";
        return false;
    }

    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digest_length = 0;

    if (EVP_DigestFinal_ex(
            context.get(),
            digest,
            &digest_length
        ) != 1) {
        error_message = "Hash finalization failed";
        return false;
    }

    std::ostringstream output;

    for (unsigned int i = 0; i < digest_length; ++i) {
        output << std::hex
               << std::setw(2)
               << std::setfill('0')
               << static_cast<unsigned int>(digest[i]);
    }

    hash = output.str();

    return true;
}
