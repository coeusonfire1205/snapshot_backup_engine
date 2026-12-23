#ifndef SNAPSHOT_MANAGER_HPP
#define SNAPSHOT_MANAGER_HPP

#include <filesystem>
#include <string>

class SnapshotManager {
public:
    SnapshotManager(
        std::filesystem::path object_directory,
        std::filesystem::path snapshot_directory
    );

    bool create_snapshot(
        const std::filesystem::path& source,
        std::string& snapshot_id,
        std::string& error
    );

private:
    std::filesystem::path object_directory_;
    std::filesystem::path snapshot_directory_;
};

#endif
