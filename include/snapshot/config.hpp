
#ifndef SNAPSHOT_CONFIG_HPP
#define SNAPSHOT_CONFIG_HPP

#include <filesystem>
#include <string>

struct SnapshotConfig {
    std::filesystem::path object_directory = "objects";
    std::filesystem::path snapshot_directory = "snapshots";
};

bool load_config(
    const std::filesystem::path& file,
    SnapshotConfig& config,
    std::string& error
);

#endif

