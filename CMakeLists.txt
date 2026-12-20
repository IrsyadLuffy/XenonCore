
cmake_minimum_required(VERSION 3.20)

project(XenonCore
    VERSION 0.3.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(xenoncore
    src/main.cpp
    src/cpu.cpp
)

target_include_directories(xenoncore PRIVATE include)

enable_testing()

# CPU tests
add_executable(cpu_tests
    tests/cpu_tests.cpp
    src/cpu.cpp
)

target_include_directories(cpu_tests PRIVATE include)

add_test(
    NAME XenonCPU_Tests
    COMMAND cpu_tests
)

# Memory tests
add_executable(memory_tests
    tests/memory_tests.cpp
)

target_include_directories(memory_tests PRIVATE include)

add_test(
    NAME XenonMemory_Tests
    COMMAND memory_tests
)

# CPU memory integration tests
add_executable(cpu_memory_tests
    tests/cpu_memory_tests.cpp
    src/cpu.cpp
)

target_include_directories(cpu_memory_tests PRIVATE include)

add_test(
    NAME XenonCPU_Memory_Tests
    COMMAND cpu_memory_tests
)
