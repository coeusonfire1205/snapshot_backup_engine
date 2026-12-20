#include <filesystem>
#include <iostream>
#include <system_error>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: snapstore <source-file> <backup-file>\n";
        return 1;
    }

    std::error_code error;
    std::filesystem::copy_file(argv[1], argv[2], error);

    if (error) {
        std::cerr << "Copy failed: " << error.message() << '\n';
        return 1;
    }

    std::cout << "Backup created: " << argv[2] << '\n';
    return 0;
}