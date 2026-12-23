
#ifndef SNAPSHOT_RETENTION_HPP
#define SNAPSHOT_RETENTION_HPP

#include <filesystem>
#include <string>

bool delete_snapshot(
    const std::string& snapshot_id,
    const std::filesystem::path& snapshot_directory,
    const std::filesystem::path& object_directory,
    std::string& error
);

#endif

