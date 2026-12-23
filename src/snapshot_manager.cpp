#include "snapshot/snapshot_manager.hpp"
#include "snapshot/object_store.hpp"
#include "snapshot/manifest.hpp"

#include <chrono>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <system_error>

SnapshotManager::SnapshotManager(
    std::filesystem::path object_directory,
    std::filesystem::path snapshot_directory
)
    : object_directory_(std::move(object_directory)),
      snapshot_directory_(std::move(snapshot_directory)) {}

bool SnapshotManager::create_snapshot(
    const std::filesystem::path& source,
    std::string& snapshot_id,
    std::string& error
) {
    std::error_code ec;

    if (!std::filesystem::is_directory(source, ec) || ec) {
        error = "Source must be an accessible directory";
        return false;
    }

    std::filesystem::create_directories(
        object_directory_, ec
    );

    if (ec) {
        error = "Cannot create object directory: " + ec.message();
        return false;
    }

    std::filesystem::create_directories(
        snapshot_directory_, ec
    );

    if (ec) {
        error = "Cannot create snapshot directory: " + ec.message();
        return false;
    }

    const auto now = std::chrono::system_clock::now();
    const auto timestamp =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()
        ).count();

    snapshot_id = "snapshot-" + std::to_string(timestamp);

    Manifest manifest;
    manifest.snapshot_id = snapshot_id;
    manifest.source_directory = std::filesystem::absolute(source).string();

    ObjectStore store(object_directory_);

    for (const auto& item :
         std::filesystem::recursive_directory_iterator(source)) {

        if (!item.is_regular_file()) {
            continue;
        }

        const auto relative =
            std::filesystem::relative(item.path(), source);

        std::string object_id;
        bool reused = false;

        if (!store.put(item.path(), object_id, reused, error)) {
            return false;
        }

        manifest.files.push_back({
            relative.generic_string(),
            object_id
        });
    }

    const auto manifest_path =
        snapshot_directory_ / (snapshot_id + ".manifest");

    return save_manifest(manifest, manifest_path, error);
}
