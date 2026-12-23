#include "snapshot/hasher.hpp"
#include <openssl/evp.h>
#include <array>
#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>
bool sha256_file
(
    const std::filesystem::path& file,
    std::string& hash,
    std::string& error
)
{
    std::ifstream input(file, std::ios::binary);

    if (!input) {
        error = "Cannot open file: " + file.string();
        return false;
    }

    using Context = std::unique_ptr<
        EVP_MD_CTX,
        decltype(&EVP_MD_CTX_free)
    >;

    Context context(EVP_MD_CTX_new(), EVP_MD_CTX_free);

    if (!context) {
        error = "Cannot allocate SHA-256 context";
        return false;
    }

    if (EVP_DigestInit_ex(
            context.get(), EVP_sha256(), nullptr
        ) != 1) {
        error = "SHA-256 initialization failed";
        return false;
    }

    std::array<char, 8192> buffer{};

    while (input) {
        input.read(buffer.data(), buffer.size());

        const auto count = input.gcount();

        if (count > 0 &&
            EVP_DigestUpdate(
                context.get(),
                buffer.data(),
                static_cast<size_t>(count)
            ) != 1) {
            error = "SHA-256 update failed";
            return false;
        }
    }

    if (input.bad()) {
        error = "File read failed";
        return false;
    }

    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int length = 0;

    if (EVP_DigestFinal_ex(
            context.get(), digest, &length
        ) != 1) {
        error = "SHA-256 finalization failed";
        return false;
    }

    std::ostringstream result;

    for (unsigned int i = 0; i < length; ++i) {
        result << std::hex
               << std::setw(2)
               << std::setfill('0')
               << static_cast<unsigned int>(digest[i]);
    }

    hash = result.str();
    return true;
}
