
#include "snapshot/retention.hpp"
#include "snapshot/manifest.hpp"

#include <filesystem>
#include <set>
#include <string>
#include <system_error>

namespace fs = std::filesystem;

bool delete_snapshot(
    const std::string& snapshot_id,
    const fs::path& snapshot_directory,
    const fs::path& object_directory,
    std::string& error
) {
    if (snapshot_id.empty() ||
        snapshot_id.find('/') != std::string::npos ||
        snapshot_id.find('\\') != std::string::npos ||
        snapshot_id.find("..") != std::string::npos) {
        error = "Invalid snapshot ID";
        return false;
    }

    const auto target =
        snapshot_directory / (snapshot_id + ".manifest");

    std::error_code ec;

    if (!fs::is_regular_file(target, ec) || ec) {
        error = "Snapshot manifest not found";
        return false;
    }

    fs::remove(target, ec);

    if (ec) {
        error = "Cannot delete manifest: " + ec.message();
        return false;
    }

    std::set<std::string> referenced;

    if (fs::exists(snapshot_directory, ec)) {
        for (const auto& item : fs::directory_iterator(snapshot_directory)) {
            if (!item.is_regular_file() ||
                item.path().extension() != ".manifest") {
                continue;
            }

            Manifest manifest;

            if (!load_manifest(item.path(), manifest, error)) {
                // Fail closed: don't garbage-collect objects if any
                // remaining manifest cannot be understood.
                return false;
            }

            for (const auto& entry : manifest.files) {
                referenced.insert(entry.object_id);
            }
        }
    }

    if (ec) {
        error = "Cannot scan manifests: " + ec.message();
        return false;
    }

    if (!fs::exists(object_directory, ec)) {
        return !ec;
    }

    for (const auto& prefix : fs::directory_iterator(object_directory)) {
        if (!prefix.is_directory()) {
            continue;
        }

        for (const auto& object : fs::directory_iterator(prefix.path())) {
            if (!object.is_regular_file()) {
                continue;
            }

            const auto id = object.path().filename().string();

            if (referenced.count(id) == 0) {
                fs::remove(object.path(), ec);

                if (ec) {
                    error = "Cannot remove unused object: " + ec.message();
                    return false;
                }
            }
        }
    }

    return true;
}

