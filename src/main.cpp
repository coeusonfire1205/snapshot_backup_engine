#include <filesystem>
#include <iostream>
#include <system_error>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: snapstore <source-file> <backup-file>\n";
        return 1;
    }// this is the 3 as the arg has 3 the 1 holds the source filename and the 2 holds the backup fileanme

    std::error_code error;
    std::filesystem::copy_file(argv[1], argv[2], error);

    if (error) {
        std::cerr << "Copy failed: " << error.message() << '\n';
        return 1;
    }

    std::cout << "Backup created: " << argv[2] << '\n';
    return 0;
}
// the copy_file reports an error if the destination already exist
//protecting the erlier copy