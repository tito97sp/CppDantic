cmake_minimum_required(VERSION 3.30)

project(cpp26_reflection_demo LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(nlohmann_json)

add_executable(reflection_demo
    src/main.cpp
)

target_link_libraries(reflection_demo
    PRIVATE
        nlohmann_json::nlohmann_json
)

target_compile_features(reflection_demo PRIVATE cxx_std_26)

# GCC 16 reflection support
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(reflection_demo PRIVATE
        -freflection
    )
endif()

# Bloomberg clang-p2996
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(reflection_demo PRIVATE
        -freflection
    )
endif()