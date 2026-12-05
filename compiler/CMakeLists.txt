# ================================================
# CURY COMPILER
# ARQYON Tech
# ================================================

function(cury_enable_warnings target)

    if(MSVC)

        target_compile_options(
            ${target} PRIVATE
            /W4
        )

    elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")

        target_compile_options(
            ${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
            -Wstrict-prototypes
        )

    endif()

endfunction()

# Source Manager

add_library(
    cury_source STATIC
    src/source/source.c
)

target_include_directories(
    cury_source PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Token System

add_library(
    cury_token STATIC
    src/lexer/token.c
)

target_include_directories(
    cury_token PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Lexical Analyzer

add_library(
    cury_lexer STATIC
    src/lexer/lexer.c
    src/lexer/keyword.c
)

# Diagnostic System

add_library(
    cury_diagnostic STATIC
    src/diagnostics/diagnostic.c
)

target_include_directories(
    cury_diagnostic PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    cury_diagnostic PUBLIC
    cury_token
)

cury_enable_warnings(cury_diagnostic)

target_include_directories(
    cury_lexer PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    cury_lexer PUBLIC
    cury_source
    cury_token
    cury_diagnostic
)

# Compiler Executable

add_executable(
    curyc
    src/driver/main.c
)

target_link_libraries(
    curyc PRIVATE
    cury_lexer
)

# Version Information

target_compile_definitions(
    curyc PRIVATE
    CURY_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    CURY_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    CURY_VERSION_PATCH=${PROJECT_VERSION_PATCH}
    CURY_VERSION_SUFFIX="-dev"
)

# Compiler Warnings

cury_enable_warnings(cury_source)
cury_enable_warnings(cury_token)
cury_enable_warnings(cury_lexer)
cury_enable_warnings(curyc)