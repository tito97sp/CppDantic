# CppDantic

CppDantic is a C++ library that provides powerful reflection capabilities, enabling developers to easily serialize and deserialize C++ objects to and from JSON format. Inspired by Python's Pydantic, CppDantic allows for seamless integration of JSON handling in C++ applications, making it easier to work with complex data structures and APIs.

## Requirements

- C++ 26 compatible compiler (e.g., g++ 16 or later)
- CMake 3.20 or later
- nlohmann/json library (included as a dependency)

## Testing

To test the CppDantic library, you can use the provided `docker-compose.yaml` file to set up a development environment with C++ 26 support. Follow these steps:

```bash
# Build and start the Docker container
docker-compose up --build

# Access the container's shell
docker-compose exec cpp26 bash

# Inside the container, navigate to the workspace and build the project
cd /workspace
mkdir build && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=~/.local -DCMAKE_CXX_COMPILER=g++-16   && cmake --build . 

# Run the examples
./bin/examples/<example_name>
```