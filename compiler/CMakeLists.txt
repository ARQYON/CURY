add_library(
    cury_source
    STATIC
    src/source/source.c
)

target_include_directories(
    cury_source
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(
    curyc
    src/driver/main.c
)

target_link_libraries(
    curyc
    PRIVATE
    cury_source
)

target_include_directories(
    curyc
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(
    curyc
    PRIVATE
    CURY_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    CURY_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    CURY_VERSION_PATCH=${PROJECT_VERSION_PATCH}
    CURY_VERSION_SUFFIX="-dev"
)

# Strict compiler warnings
if(MSVC)
    target_compile_options(
        curyc PRIVATE
        /W4
    )
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(
    cury_source PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
    -Wstrict-prototypes
)
endif()