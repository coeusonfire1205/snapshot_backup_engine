
#include "snapshot/config.hpp"

#include <fstream>
#include <string>

bool load_config(
    const std::filesystem::path& file,
    SnapshotConfig& config,
    std::string& error
) {
    std::ifstream input(file);

    if (!input) {
        error = "Cannot open configuration file";
        return false;
    }

    std::string line;

    while (std::getline(input, line)) {
        if (line.empty() || line[0] == '#' || line[0] == '[') {
            continue;
        }

        const auto separator = line.find('=');

        if (separator == std::string::npos) {
            continue;
        }

        const std::string key = line.substr(0, separator);
        const std::string value = line.substr(separator + 1);

        if (key == "object_directory") {
            config.object_directory = value;
        } else if (key == "snapshot_directory") {
            config.snapshot_directory = value;
        }
    }

    return true;
}

