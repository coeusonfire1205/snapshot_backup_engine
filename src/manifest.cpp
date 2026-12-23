#include "snapshot/manifest.hpp"

#include <fstream>
#include <iomanip>

bool save_manifest(
    const Manifest& manifest,
    const std::filesystem::path& destination,
    std::string& error
) {
    std::ofstream output(destination);

    if (!output) {
        error = "Cannot create manifest";
        return false;
    }

    output << "SNAPSHOT_V1\n";
    output << std::quoted(manifest.snapshot_id) << '\n';
    output << std::quoted(manifest.source_directory) << '\n';
    output << manifest.files.size() << '\n';

    for (const auto& entry : manifest.files) {
        output << std::quoted(entry.relative_path) << ' '
               << std::quoted(entry.object_id) << '\n';
    }

    if (!output) {
        error = "Failed while writing manifest";
        return false;
    }

    return true;
}

bool load_manifest(
    const std::filesystem::path& source,
    Manifest& manifest,
    std::string& error
) {
    std::ifstream input(source);

    if (!input) {
        error = "Cannot open manifest";
        return false;
    }

    std::string version;

    if (!std::getline(input, version) || version != "SNAPSHOT_V1") {
        error = "Unsupported or invalid manifest";
        return false;
    }

    if (!(input >> std::quoted(manifest.snapshot_id)
                >> std::quoted(manifest.source_directory))) {
        error = "Invalid manifest metadata";
        return false;
    }

    std::size_t count = 0;

    if (!(input >> count)) {
        error = "Invalid manifest file count";
        return false;
    }

    manifest.files.clear();

    for (std::size_t i = 0; i < count; ++i) {
        ManifestEntry entry;

        if (!(input >> std::quoted(entry.relative_path)
                   >> std::quoted(entry.object_id))) {
            error = "Invalid manifest entry";
            return false;
        }

        manifest.files.push_back(std::move(entry));
    }

    return true;
}
