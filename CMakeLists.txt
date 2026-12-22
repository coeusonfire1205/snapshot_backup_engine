cmake_minimum_required(VERSION 3.20)

project(Snapshot LANGUAGES CXX)

find_package(OpenSSL REQUIRED)

add_executable(snapstore
    src/main.cpp
    src/hasher.cpp
)

target_include_directories(snapstore PRIVATE include)

target_compile_features(snapstore PRIVATE cxx_std_17)

target_link_libraries(snapstore PRIVATE OpenSSL::Crypto)
