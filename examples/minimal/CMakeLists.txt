# CppDantic Minimal Example

add_executable(example_cppdantic_minimal
    main.cpp
)

target_link_libraries(example_cppdantic_minimal
    PRIVATE
        cppdantic
        nlohmann_json::nlohmann_json
)

target_compile_features(example_cppdantic_minimal PRIVATE cxx_std_26)

# GCC 16 reflection support
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(example_cppdantic_minimal PRIVATE
        -freflection
    )
endif()

# Bloomberg clang-p2996
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(example_cppdantic_minimal PRIVATE
        -freflection
    )
endif()

set_target_properties(example_cppdantic_minimal PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/examples"
)

install(TARGETS example_cppdantic_minimal
    RUNTIME DESTINATION bin/examples
)