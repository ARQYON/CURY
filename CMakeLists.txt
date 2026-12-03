cmake_minimum_required(VERSION 3.20)

project(
    Cury
    VERSION 0.1.0
    DESCRIPTION "Cury Programming Language"
    LANGUAGES C
)

# C programming standard
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Generate compilation database
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Executable and library output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Testing infrastructure
include(CTest)

# Compiler module
add_subdirectory(compiler)

# Automated compiler tests
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

# Build information
message(STATUS "----------------------------------------")
message(STATUS "Cury Programming Language")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "C Standard: ${CMAKE_C_STANDARD}")
message(STATUS "Compiler: ${CMAKE_C_COMPILER_ID}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "----------------------------------------")