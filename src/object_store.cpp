#include "snapshot/object_store.hpp"
#include "snapshot/hasher.hpp"

#include <filesystem>
#include <system_error>

ObjectStore::ObjectStore(std::filesystem::path root)
    : root_(std::move(root)) {}

std::filesystem::path ObjectStore::get_path(
    const std::string& object_id
) const {
    return root_ / object_id.substr(0, 2) / object_id;
}

bool ObjectStore::put(
    const std::filesystem::path& source,
    std::string& object_id,
    bool& reused,
    std::string& error
) {
    reused = false;

    if (!sha256_file(source, object_id, error)) {
        return false;
    }

    const auto destination = get_path(object_id);

    std::error_code ec;

    std::filesystem::create_directories(
        destination.parent_path(), ec
    );

    if (ec) {
        error = "Cannot create object directory: " + ec.message();
        return false;
    }

    if (std::filesystem::exists(destination, ec)) {
        if (ec) {
            error = "Cannot inspect existing object: " + ec.message();
            return false;
        }

        std::string existing_hash;

        if (!sha256_file(destination, existing_hash, error)) {
            return false;
        }

        if (existing_hash != object_id) {
            error = "Existing object failed integrity verification";
            return false;
        }

        reused = true;
        return true;
    }

    // Copy to a temporary file before publishing the object.
    const auto temporary = destination.string() + ".tmp";

    std::filesystem::copy_file(
        source,
        temporary,
        std::filesystem::copy_options::overwrite_existing,
        ec
    );

    if (ec) {
        error = "Object copy failed: " + ec.message();
        return false;
    }

    std::string copied_hash;

    if (!sha256_file(temporary, copied_hash, error) ||
        copied_hash != object_id) {
        std::filesystem::remove(temporary, ec);
        if (error.empty()) {
            error = "Copied object failed integrity verification";
        }
        return false;
    }

    // Do not overwrite an object that another process may have published.
    std::filesystem::rename(temporary, destination, ec);

    if (ec) {
        // Another process may have won the race. Verify its object.
        std::filesystem::remove(temporary, ec);

        if (!std::filesystem::exists(destination)) {
            error = "Could not publish object";
            return false;
        }

        std::string existing_hash;

        if (!sha256_file(destination, existing_hash, error) ||
            existing_hash != object_id) {
            error = "Object publication race: existing object is invalid";
            return false;
        }

        reused = true;
    }

    return true;
}
