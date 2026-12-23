
#include "snapshot/snapshot_manager.hpp"
#include "snapshot/restore.hpp"
#include "snapshot/manifest.hpp"
#include "snapshot/retention.hpp"
#include "snapshot/config.hpp"

#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

void print_usage() {
    std::cout
        << "Snapshot Backup Engine\n\n"
        << "Commands:\n"
        << "  snapstore backup <source-directory>\n"
        << "  snapstore restore <snapshot-id> <destination>\n"
        << "  snapstore list\n"
        << "  snapstore delete <snapshot-id>\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    SnapshotConfig config;
    std::string error;

    // Use defaults if the optional config file isn't present.
    if (fs::exists("config/snapshot.conf")) {
        if (!load_config("config/snapshot.conf", config, error)) {
            std::cerr << error << '\n';
            return 1;
        }
    }

    const std::string command = argv[1];

    if (command == "backup") {
        if (argc != 3) {
            print_usage();
            return 1;
        }

        SnapshotManager manager(
            config.object_directory,
            config.snapshot_directory
        );

        std::string snapshot_id;

        if (!manager.create_snapshot(argv[2], snapshot_id, error)) {
            std::cerr << "Backup failed: " << error << '\n';
            return 1;
        }

        std::cout << "Backup completed.\n";
        std::cout << "Snapshot ID: " << snapshot_id << '\n';

        return 0;
    }

    if (command == "restore") {
        if (argc != 4) {
            print_usage();
            return 1;
        }

        const auto manifest =
            config.snapshot_directory /
            (std::string(argv[2]) + ".manifest");

        if (!restore_snapshot(
                manifest,
                config.object_directory,
                argv[3],
                error
            )) {
            std::cerr << "Restore failed: " << error << '\n';
            return 1;
        }

        std::cout << "Restore completed.\n";
        return 0;
    }

    if (command == "list") {
        if (argc != 2) {
            print_usage();
            return 1;
        }

        std::error_code ec;

        if (!fs::exists(config.snapshot_directory, ec)) {
            std::cout << "No snapshots found.\n";
            return ec ? 1 : 0;
        }

        for (const auto& item :
             fs::directory_iterator(config.snapshot_directory, ec)) {
            if (item.is_regular_file() &&
                item.path().extension() == ".manifest") {
                std::cout << item.path().stem().string() << '\n';
            }
        }

        if (ec) {
            std::cerr << "Could not list snapshots: "
                      << ec.message() << '\n';
            return 1;
        }

        return 0;
    }

    if (command == "delete") {
        if (argc != 3) {
            print_usage();
            return 1;
        }

        if (!delete_snapshot(
                argv[2],
                config.snapshot_directory,
                config.object_directory,
                error
            )) {
            std::cerr << "Delete failed: " << error << '\n';
            return 1;
        }

        std::cout << "Snapshot deleted and unused objects collected.\n";
        return 0;
    }

    print_usage();
    return 1;
}

