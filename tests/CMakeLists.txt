# ================================================
# CURY AUTOMATED TESTING
# ARQYON Tech
# ================================================

function(add_cury_cli_test test_name)

    add_test(
        NAME ${test_name}
        COMMAND
            ${CMAKE_COMMAND}
            "-DCURY_COMPILER=$<TARGET_FILE:curyc>"
            "-DTEST_CASE=${test_name}"
            -P
            "${CMAKE_CURRENT_SOURCE_DIR}/integration/cli/cli_test.cmake"
    )

    set_tests_properties(
        ${test_name}
        PROPERTIES
        TIMEOUT 10
        LABELS "cli;integration"
    )

endfunction()

# Existing CLI Integration Tests

add_cury_cli_test(cli_version)
add_cury_cli_test(cli_version_short)
add_cury_cli_test(cli_help)
add_cury_cli_test(cli_help_short)
add_cury_cli_test(cli_no_arguments)
add_cury_cli_test(cli_invalid_argument)
add_cury_cli_test(cli_multiple_arguments)
add_cury_cli_test(cli_source_not_supported)

# Source Manager

add_executable(
    test_source
    unit/test_source.c
)

target_link_libraries(
    test_source PRIVATE
    cury_source
)

set(
    CURY_TEST_SOURCE_FILE
    "${PROJECT_SOURCE_DIR}/examples/fundamentals/hello.cy"
)

if(NOT EXISTS "${CURY_TEST_SOURCE_FILE}")

    message(
        FATAL_ERROR
        "Missing source test fixture: ${CURY_TEST_SOURCE_FILE}"
    )

endif()

add_test(
    NAME source_manager
    COMMAND
        $<TARGET_FILE:test_source>
        "${CURY_TEST_SOURCE_FILE}"
)

set_tests_properties(
    source_manager
    PROPERTIES
    TIMEOUT 10
    LABELS "source;unit"
)

# Token System

add_executable(
    test_token
    unit/test_token.c
)

target_link_libraries(
    test_token PRIVATE
    cury_token
)

add_test(
    NAME token_system
    COMMAND $<TARGET_FILE:test_token>
)

set_tests_properties(
    token_system
    PROPERTIES
    TIMEOUT 10
    LABELS "token;unit"
)

# Lexer Foundation

add_executable(
    test_lexer
    unit/test_lexer.c
)

target_link_libraries(
    test_lexer PRIVATE
    cury_lexer
)

add_test(
    NAME lexer_foundation
    COMMAND $<TARGET_FILE:test_lexer>
)

set_tests_properties(
    lexer_foundation
    PROPERTIES
    TIMEOUT 10
    LABELS "lexer;unit"
)

# Keywords and Identifiers

add_executable(
    test_keyword
    unit/test_keyword.c
)

target_link_libraries(
    test_keyword PRIVATE
    cury_lexer
)

add_test(
    NAME lexer_keywords
    COMMAND $<TARGET_FILE:test_keyword>
)

set_tests_properties(
    lexer_keywords
    PROPERTIES
    TIMEOUT 10
    LABELS "lexer;keyword;unit"
)

# ================================================
# Token CLI Integration Tests
# ================================================

set(
    CURY_VARIABLES_FIXTURE
    "${PROJECT_SOURCE_DIR}/examples/fundamentals/variables.cy"
)

if(NOT EXISTS "${CURY_VARIABLES_FIXTURE}")

    message(
        FATAL_ERROR
        "Missing variables fixture: ${CURY_VARIABLES_FIXTURE}"
    )

endif()

# Generate invalid source inside the build directory.

set(
    CURY_INVALID_FIXTURE
    "${CMAKE_CURRENT_BINARY_DIR}/invalid_source.cy"
)

file(
    WRITE
    "${CURY_INVALID_FIXTURE}"
    "let value = @\n"
)

function(add_cury_token_cli_test test_name source_file)

    add_test(
        NAME ${test_name}
        COMMAND
            ${CMAKE_COMMAND}
            "-DCURY_COMPILER=$<TARGET_FILE:curyc>"
            "-DTEST_CASE=${test_name}"
            "-DSOURCE_FILE=${source_file}"
            -P
            "${CMAKE_CURRENT_SOURCE_DIR}/integration/cli/token_cli_test.cmake"
    )

    set_tests_properties(
        ${test_name}
        PROPERTIES
        TIMEOUT 10
        LABELS "cli;lexer;integration"
    )

endfunction()

add_cury_token_cli_test(
    cli_tokens_valid
    "${CURY_VARIABLES_FIXTURE}"
)

add_cury_token_cli_test(
    cli_tokens_missing_argument
    "${CURY_VARIABLES_FIXTURE}"
)

add_cury_token_cli_test(
    cli_tokens_missing_file
    "${CURY_VARIABLES_FIXTURE}"
)

add_cury_token_cli_test(
    cli_tokens_invalid_source
    "${CURY_INVALID_FIXTURE}"
)

# ================================================
# String Literal Tests
# ================================================

add_executable(
    test_lexer_string
    unit/test_lexer_string.c
)

target_link_libraries(
    test_lexer_string PRIVATE
    cury_lexer
)

add_test(
    NAME lexer_strings
    COMMAND $<TARGET_FILE:test_lexer_string>
)

set_tests_properties(
    lexer_strings
    PROPERTIES
    TIMEOUT 10
    LABELS "lexer;string;unit"
)

# ================================================
# Numeric Literal Tests
# ================================================

add_executable(
    test_lexer_number
    unit/test_lexer_number.c
)

target_link_libraries(
    test_lexer_number PRIVATE
    cury_lexer
)

add_test(
    NAME lexer_numbers
    COMMAND $<TARGET_FILE:test_lexer_number>
)

set_tests_properties(
    lexer_numbers
    PROPERTIES
    TIMEOUT 10
    LABELS "lexer;number;unit"
)

# ================================================
# Character Literal Tests
# ================================================

add_executable(
    test_lexer_character
    unit/test_lexer_character.c
)

target_link_libraries(
    test_lexer_character PRIVATE
    cury_lexer
)

add_test(
    NAME lexer_characters
    COMMAND $<TARGET_FILE:test_lexer_character>
)

set_tests_properties(
    lexer_characters
    PROPERTIES
    TIMEOUT 10
    LABELS "lexer;character;unit"
)

# ================================================
# Structured Diagnostic Tests
# ================================================

add_executable(
    test_diagnostic
    unit/test_diagnostic.c
)

target_link_libraries(
    test_diagnostic PRIVATE
    cury_lexer
    cury_diagnostic
)

add_test(
    NAME lexer_diagnostics
    COMMAND $<TARGET_FILE:test_diagnostic>
)

set_tests_properties(
    lexer_diagnostics
    PROPERTIES
    TIMEOUT 10
    LABELS "lexer;diagnostic;unit"
)

# ================================================
# Configuration Summary
# ================================================

message(STATUS "Cury automated testing enabled")
message(STATUS "  Original CLI tests: 8")
message(STATUS "  Source manager tests: 1")
message(STATUS "  Token system tests: 1")
message(STATUS "  Lexer foundation tests: 1")
message(STATUS "  Keyword tests: 1")
message(STATUS "  Token CLI tests: 4")
message(STATUS "  String literal tests: 1")
message(STATUS "  Numeric literal tests: 1")
message(STATUS "  Character literal tests: 1")
message(STATUS "  Comment recognition tests: 1")
message(STATUS "  Structured diagnostic tests: 1")
message(STATUS "  Total registered tests: 21")