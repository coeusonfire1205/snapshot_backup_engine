#include <filesystem>
#include <iostream>
#include <system_error>
#include <string>

#include "hasher.hpp"

int main(int argc, char* argv[]) {

    if (argc != 3) {
        std::cerr
            << "Usage: snapstore <source-file> <backup-file>\n";
        return 1;
    }

    std::error_code error;

    std::filesystem::copy_file(
        argv[1],
        argv[2],
        error
    );

    if (error) {
        std::cerr << "Copy failed: "
                  << error.message() << '\n';
        return 1;
    }

    std::cout << "Backup created: "
              << argv[2] << '\n';

    std::string source_hash;
    std::string backup_hash;
    std::string hash_error;

    if (!sha256_file(argv[1], source_hash, hash_error)) {
        std::cerr << "Source hashing failed: "
                  << hash_error << '\n';
        return 1;
    }

    if (!sha256_file(argv[2], backup_hash, hash_error)) {
        std::cerr << "Backup hashing failed: "
                  << hash_error << '\n';
        return 1;
    }

    std::cout << "\nSource SHA-256: "
              << source_hash << '\n';

    std::cout << "Backup SHA-256: "
              << backup_hash << '\n';

    if (source_hash == backup_hash) {
        std::cout << "\nIntegrity verified!\n";
    } else {
        std::cerr << "\nIntegrity verification failed!\n";
        return 1;
    }

    return 0;
}
