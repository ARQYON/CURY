# ================================================
# CURY COMPILER
# ARQYON Tech
# ================================================

# -----------------------------------------------
# Source Manager Library
# -----------------------------------------------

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

# -----------------------------------------------
# Token System Library
# -----------------------------------------------

add_library(
    cury_token
    STATIC
    src/lexer/token.c
)

target_include_directories(
    cury_token
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# -----------------------------------------------
# Compiler Executable
# -----------------------------------------------

add_executable(
    curyc
    src/driver/main.c
)

target_include_directories(
    curyc
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    curyc
    PRIVATE
    cury_source
    cury_token
)

# -----------------------------------------------
# Compiler Version
# -----------------------------------------------

target_compile_definitions(
    curyc
    PRIVATE
    CURY_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    CURY_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    CURY_VERSION_PATCH=${PROJECT_VERSION_PATCH}
    CURY_VERSION_SUFFIX="-dev"
)

# -----------------------------------------------
# Compiler Warning Configuration
# -----------------------------------------------

function(cury_enable_warnings target)

    if(MSVC)

        target_compile_options(
            ${target}
            PRIVATE
            /W4
        )

    elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")

        target_compile_options(
            ${target}
            PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
            -Wstrict-prototypes
        )

    endif()

endfunction()

# Apply warnings to all compiler components.

cury_enable_warnings(cury_source)
cury_enable_warnings(cury_token)
cury_enable_warnings(curyc)