cmake_minimum_required(VERSION 3.20)

project(Snapshot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenSSL REQUIRED)

add_executable(snapstore
    src/main.cpp
    src/hasher.cpp
    src/object_store.cpp
    src/manifest.cpp
    src/snapshot_manager.cpp
    src/restore.cpp
    src/retention.cpp
    src/config.cpp
)

target_include_directories(snapstore PRIVATE include)

target_link_libraries(snapstore PRIVATE OpenSSL::Crypto)

target_compile_options(snapstore PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
