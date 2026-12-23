#ifndef SNAPSHOT_OBJECT_STORE_HPP
#define SNAPSHOT_OBJECT_STORE_HPP

#include <filesystem>
#include <string>

class ObjectStore {
public:
    explicit ObjectStore(std::filesystem::path root);

    bool put(
        const std::filesystem::path& source,
        std::string& object_id,
        bool& reused,
        std::string& error
    );

    std::filesystem::path get_path(
        const std::string& object_id
    ) const;

private:
    std::filesystem::path root_;
};

#endif
