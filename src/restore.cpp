#include "snapshot/restore.hpp"
#include "snapshot/manifest.hpp"
#include "snapshot/hasher.hpp"

#include <filesystem>
#include <system_error>

bool restore_snapshot(
    const std::filesystem::path& manifest_path,
    const std::filesystem::path& object_directory,
    const std::filesystem::path& destination,
    std::string& error
) {
    Manifest manifest;

    if (!load_manifest(manifest_path, manifest, error)) {
        return false;
    }

    std::error_code ec;

    std::filesystem::create_directories(destination, ec);

    if (ec) {
        error = "Cannot create restore directory: " + ec.message();
        return false;
    }

    for (const auto& entry : manifest.files) {
        // Reject absolute paths and path traversal in the manifest.
        const std::filesystem::path relative(entry.relative_path);

        if (relative.is_absolute()) {
            error = "Manifest contains an absolute path";
            return false;
        }

        for (const auto& component : relative) {
            if (component == "..") {
                error = "Manifest contains an unsafe path";
                return false;
            }
        }

        if (entry.object_id.size() != 64) {
            error = "Manifest contains an invalid object ID";
            return false;
        }

        const auto object_path =
            object_directory /
            entry.object_id.substr(0, 2) /
            entry.object_id;

        std::string actual_hash;

        if (!sha256_file(object_path, actual_hash, error)) {
            return false;
        }

        if (actual_hash != entry.object_id) {
            error = "Object integrity check failed: " + entry.object_id;
            return false;
        }

        const auto output_path = destination / relative;

        std::filesystem::create_directories(
            output_path.parent_path(), ec
        );

        if (ec) {
            error = "Cannot create restore subdirectory: " + ec.message();
            return false;
        }

        std::filesystem::copy_file(
            object_path,
            output_path,
            std::filesystem::copy_options::overwrite_existing,
            ec
        );

        if (ec) {
            error = "Restore copy failed: " + ec.message();
            return false;
        }
    }

    return true;
}
