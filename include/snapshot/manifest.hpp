#ifndef SNAPSHOT_MANIFEST_HPP
#define SNAPSHOT_MANIFEST_HPP

#include <filesystem>
#include <string>
#include <vector>

struct ManifestEntry {
    std::string relative_path;
    std::string object_id;
};

struct Manifest {
    std::string snapshot_id;
    std::string source_directory;
    std::vector<ManifestEntry> files;
};

bool save_manifest(
    const Manifest& manifest,
    const std::filesystem::path& destination,
    std::string& error
);

bool load_manifest(
    const std::filesystem::path& source,
    Manifest& manifest,
    std::string& error
);

#endif
