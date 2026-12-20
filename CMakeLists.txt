cmake_minimum_required(VERSION 3.20)
project(Snapshot LANGUAGES CXX)

add_executable(snapstore src/main.cpp)
target_compile_features(snapstore PRIVATE cxx_std_17)