cmake_minimum_required(VERSION 3.30)

project(cppdantic LANGUAGES CXX)

find_package(nlohmann_json REQUIRED)

add_library(cppdantic INTERFACE)
target_include_directories(cppdantic INTERFACE src/include)

# CppDantic Examples
add_subdirectory(examples)