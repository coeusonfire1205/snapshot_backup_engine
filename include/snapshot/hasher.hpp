#ifndef HASHER_HPP
#define HASHER_HPP

#include <filesystem>
#include <string>

bool sha256_file(
    const std::filesystem::path& file_path,
    std::string& hash,
    std::string& error_message
);

#endif
