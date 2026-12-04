
function(add_cury_cli_test test_name)
    add_test(
        NAME ${test_name}
        COMMAND ${CMAKE_COMMAND}
            "-DCURY_COMPILER=$<TARGET_FILE:curyc>"
            "-DTEST_CASE=${test_name}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/integration/cli/cli_test.cmake"
    )

    set_tests_properties(
        ${test_name}
        PROPERTIES
        TIMEOUT 10
        LABELS "cli;integration"
    )
endfunction()

# CLI integration tests
add_cury_cli_test(cli_version)
add_cury_cli_test(cli_version_short)
add_cury_cli_test(cli_help)
add_cury_cli_test(cli_help_short)
add_cury_cli_test(cli_no_arguments)
add_cury_cli_test(cli_invalid_argument)
add_cury_cli_test(cli_multiple_arguments)
add_cury_cli_test(cli_source_not_supported)

# Source unit test
add_executable(
    test_source
    unit/test_source.c
)

target_link_libraries(
    test_source
    PRIVATE
    cury_source
)

add_test(
    NAME source_manager
    COMMAND test_source
        "${PROJECT_SOURCE_DIR}/examples/fundamentals/hello.cy"
)

set_tests_properties(
    source_manager
    PROPERTIES
    TIMEOUT 10
    LABELS "source;unit"
)
