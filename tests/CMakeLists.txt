# ================================================
# CURY AUTOMATED TESTING
# ARQYON Tech
# ================================================

# -----------------------------------------------
# CLI Integration Test Registration
# -----------------------------------------------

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

# -----------------------------------------------
# CLI Integration Tests
# -----------------------------------------------

add_cury_cli_test(cli_version)
add_cury_cli_test(cli_version_short)

add_cury_cli_test(cli_help)
add_cury_cli_test(cli_help_short)

add_cury_cli_test(cli_no_arguments)
add_cury_cli_test(cli_invalid_argument)
add_cury_cli_test(cli_multiple_arguments)
add_cury_cli_test(cli_source_not_supported)

# -----------------------------------------------
# Source Manager Unit Test
# -----------------------------------------------

add_executable(
    test_source
    unit/test_source.c
)

target_link_libraries(
    test_source
    PRIVATE
    cury_source
)

# Absolute path to the source test fixture.

set(
    CURY_TEST_SOURCE_FILE
    "${PROJECT_SOURCE_DIR}/examples/fundamentals/hello.cy"
)

# Verify that the required test fixture exists.

if(NOT EXISTS "${CURY_TEST_SOURCE_FILE}")

    message(
        FATAL_ERROR
        "Missing source test fixture: ${CURY_TEST_SOURCE_FILE}"
    )

endif()

# Register source manager test with its argument.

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

# -----------------------------------------------
# Token System Unit Test
# -----------------------------------------------

add_executable(
    test_token
    unit/test_token.c
)

target_link_libraries(
    test_token
    PRIVATE
    cury_token
)

add_test(
    NAME token_system
    COMMAND
        $<TARGET_FILE:test_token>
)

set_tests_properties(
    token_system
    PROPERTIES
    TIMEOUT 10
    LABELS "token;unit"
)

# -----------------------------------------------
# Testing Configuration Summary
# -----------------------------------------------

message(STATUS "Cury automated testing enabled")
message(STATUS "  CLI integration tests: 8")
message(STATUS "  Source manager tests: 1")
message(STATUS "  Token system tests: 1")
message(STATUS "  Total registered tests: 10")