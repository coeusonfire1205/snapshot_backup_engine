#ifndef SNAPSHOT_RESTORE_HPP
#define SNAPSHOT_RESTORE_HPP

#include <filesystem>
#include <string>

bool restore_snapshot(
    const std::filesystem::path& manifest_path,
    const std::filesystem::path& object_directory,
    const std::filesystem::path& destination,
    std::string& error
);

#endif
