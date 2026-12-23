# Snapshot Backup Engine

A standalone, content-addressed incremental snapshot backup engine built in **C++17**.

Snapshot is designed to efficiently back up directory structures by identifying files using SHA-256 content hashes, storing unique file objects, and maintaining snapshot manifests for restoration.

The primary objective is to minimise redundant storage, maintain file integrity, and provide a modular foundation for building reliable backup and recovery systems.

---

## Overview

Traditional backup systems can repeatedly store identical files across multiple backups, resulting in unnecessary storage consumption.

Snapshot addresses this problem through **content-addressed storage and whole-file deduplication**.

Instead of identifying a file only by its filename or location, Snapshot calculates its SHA-256 hash and uses that hash as its object identifier.

When a file with identical content is encountered again, the existing object can be reused rather than stored again.

### Core workflow

1. Scan the source directory.
2. Calculate SHA-256 hashes for regular files.
3. Check whether corresponding objects already exist.
4. Store new file objects in the object store.
5. Generate a snapshot manifest containing file paths and object identifiers.
6. Restore files using the manifest and stored objects.

---

## Architecture

```text
                 SOURCE DIRECTORY
                        |
                        v
                SNAPSHOT MANAGER
                        |
                        v
                  FILE SCANNER
                        |
                        v
                 SHA-256 HASHER
                        |
                        v
                 OBJECT STORE
                        |
              +---------+---------+
              |                   |
         Object Exists        New Object
              |                   |
         Reuse Object         Store Object
              |                   |
              +---------+---------+
                        |
                        v
                MANIFEST MANAGER
                        |
                        v
                SNAPSHOT MANIFEST
                        |
             +----------+----------+
             |          |          |
           RESTORE     LIST      DELETE
             |                     |
             v                     v
        FILE RECOVERY        RETENTION /
                           GARBAGE COLLECTION
```

---

## Features

| Feature | Description |
|---|---|
| Content-addressed storage | Files are identified by SHA-256 hashes. |
| Whole-file deduplication | Identical file contents reuse existing objects. |
| Snapshot creation | Captures directory file contents and relative paths. |
| Manifest-based metadata | Stores file-to-object mappings for each snapshot. |
| Integrity verification | Verifies stored object hashes during storage and restoration. |
| Snapshot restoration | Reconstructs files from manifests and stored objects. |
| Snapshot listing | Displays available snapshot manifests. |
| Retention management | Deletes snapshots and collects unreferenced objects. |
| Configuration support | Allows storage directories to be configured. |
| Modular architecture | Separates hashing, storage, manifests, restoration and retention logic. |

---

## Technology Stack

- **Language:** C++17
- **Build System:** CMake
- **Build Generator:** Ninja
- **Cryptographic Hashing:** OpenSSL EVP / SHA-256
- **Filesystem Operations:** C++ Standard Library (`std::filesystem`)
- **Platform:** Linux (Ubuntu)

---

## Project Structure

```text
snapshot_backup_engine/
│
├── CMakeLists.txt
├── README.md
├── .gitignore
│
├── include/
│   └── snapshot/
│       ├── hasher.hpp
│       ├── object_store.hpp
│       ├── manifest.hpp
│       ├── snapshot_manager.hpp
│       ├── restore.hpp
│       ├── retention.hpp
│       └── config.hpp
│
├── src/
│   ├── main.cpp
│   ├── hasher.cpp
│   ├── object_store.cpp
│   ├── manifest.cpp
│   ├── snapshot_manager.cpp
│   ├── restore.cpp
│   ├── retention.cpp
│   └── config.cpp
│
├── config/
│   └── snapshot.conf
│
├── docs/
│
├── objects/
├── snapshots/
└── build/
```

**Note:** `objects/`, `snapshots/`, and `build/` are runtime or build directories. They are not intended to be committed to the source repository.

---

## Installation and Build

### 1. Clone the repository

```bash
git clone https://github.com/coeusonfire1205/snapshot_backup_engine.git

cd snapshot_backup_engine
```

### 2. Install dependencies

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    ninja-build \
    libssl-dev
```

### 3. Configure the project

```bash
cmake -S . -B build -G Ninja
```

### 4. Compile

```bash
cmake --build build
```

The executable will be generated at:

```text
build/snapstore
```

---

## Usage

Snapshot provides a command-line interface for managing backups.

### 1. Create a backup

```bash
./build/snapstore backup test-data
```

Example output:

```text
Backup completed.
Snapshot ID: snapshot-1798056995178
```

Each backup receives a unique snapshot identifier.

### 2. List available snapshots

```bash
./build/snapstore list
```

Example output:

```text
snapshot-1798056995178
snapshot-1798057098123
```

### 3. Restore a snapshot

```bash
./build/snapstore restore \
    snapshot-1798056995178 \
    restored-data
```

The restore operation reads the snapshot manifest, retrieves the corresponding objects, verifies their SHA-256 hashes and reconstructs the directory contents.

### 4. Delete a snapshot

```bash
./build/snapstore delete snapshot-1798056995178
```

The retention manager removes the selected manifest and performs garbage collection of objects no longer referenced by remaining manifests.

**Important:** Deletion and garbage collection should be used carefully. The current implementation is intended for controlled, single-process use.

---

## Storage Design

Snapshot uses a content-addressed object store.

An object's SHA-256 hash determines its identifier and storage location.

For example:

```text
objects/
│
├── a3/
│   └── a3f5...<full-sha256-hash>
│
├── b7/
│   └── b7c2...<full-sha256-hash>
│
└── f1/
    └── f1d9...<full-sha256-hash>
```

The first two characters of the hash are used as a directory prefix to distribute stored objects.

### Why content addressing?

Consider two snapshots:

**Snapshot 1**

```text
file1.txt → SHA256_A
file2.txt → SHA256_B
file3.txt → SHA256_C
```

**Snapshot 2**

```text
file1.txt → SHA256_A
file2.txt → SHA256_B
file3.txt → SHA256_D
```

Only `file3.txt` has changed.

The engine can reuse objects A and B and store only object D.

This is whole-file deduplication: unchanged files are reused, while changed files are stored as new objects.

---

## Snapshot Manifests

Each snapshot has a corresponding manifest.

A manifest maintains:

- Snapshot identifier
- Original source directory
- Relative file paths
- SHA-256 object identifiers

Conceptually:

```text
SNAPSHOT_V1

Snapshot ID: snapshot-123
Source: /home/ubuntu/test-data

Files:
    file1.txt       → SHA256_A
    file2.txt       → SHA256_B
    documents/report.txt → SHA256_C
```

The manifest allows the restore engine to reconstruct the original file layout without storing duplicate copies of the same content.

---

## Configuration

The storage locations can be configured through:

```text
config/snapshot.conf
```

Example:

```ini
[storage]
object_directory=objects
snapshot_directory=snapshots

[integrity]
algorithm=SHA256
verify_after_write=true

[backup]
whole_file_deduplication=true
follow_symlinks=false
```

The current configuration parser reads the object and snapshot directory settings. Other settings are descriptive and are not yet independently configurable.

---

## Current Limitations

Snapshot is an evolving systems engineering project. The current implementation establishes the core backup and recovery workflow.

The following capabilities are planned improvements rather than completed features:

- Chunk-level deduplication.
- Compression of stored objects.
- Encryption at rest.
- Concurrent backup and restore operations.
- Crash recovery and transactional snapshot publication.
- Point-in-time consistent backups.
- Improved metadata integrity and manifest validation.
- Automated unit and integration testing.
- Remote object storage support.
- Performance benchmarking for large datasets.

The current implementation uses whole-file deduplication and is designed primarily for controlled local filesystem backups. It is not yet a production-hardened backup solution.

---

## Future Development

The development roadmap includes:

1. **Storage optimisation:** Chunk-based deduplication and efficient object management.
2. **Reliability:** Crash consistency, transactional metadata and concurrency controls.
3. **Security:** Encryption, stronger metadata validation and secure storage handling.
4. **Performance:** Benchmarking, parallel processing and large-file optimisation.
5. **Testing:** Automated recovery, integrity and failure-injection tests.

---

## Learning Objectives

This project explores practical systems engineering concepts:

- Content-addressable storage.
- Incremental backup design.
- Cryptographic hashing.
- Data integrity verification.
- Filesystem traversal and management.
- Metadata and manifest design.
- Storage reclamation and garbage collection.
- C++ modular software architecture.
- CMake-based build systems.

---

## Author

**Harshvardhan Singh Marwah**

B.Tech — Communication and computer engineering

GitHub: [@coeusonfire1205](https://github.com/coeusonfire1205)

---

*Snapshot Backup Engine — Building reliable storage and recovery systems through C++ and systems engineering.*
