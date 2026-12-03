if(NOT DEFINED CURY_COMPILER)
    message(FATAL_ERROR "Compiler path was not provided.")
endif()

if(NOT EXISTS "${CURY_COMPILER}")
    message(FATAL_ERROR "Cury compiler executable does not exist.")
endif()

if(NOT DEFINED TEST_CASE)
    message(FATAL_ERROR "Test case was not provided.")
endif()

set(arguments "")
set(expected_exit_code 0)
set(expected_stdout "")
set(expected_stderr "")

# Version commands
if(TEST_CASE STREQUAL "cli_version")

    set(arguments "--version")
    set(expected_stdout "Cury Compiler v0.1.0-dev")

elseif(TEST_CASE STREQUAL "cli_version_short")

    set(arguments "-v")
    set(expected_stdout "Cury Compiler v0.1.0-dev")

# Help commands
elseif(TEST_CASE STREQUAL "cli_help")

    set(arguments "--help")
    set(expected_stdout "Available options:")

elseif(TEST_CASE STREQUAL "cli_help_short")

    set(arguments "-h")
    set(expected_stdout "Available options:")

elseif(TEST_CASE STREQUAL "cli_no_arguments")

    set(expected_stdout "Available options:")

# Invalid commands
elseif(TEST_CASE STREQUAL "cli_invalid_argument")

    set(arguments "--invalid")
    set(expected_exit_code 1)
    set(expected_stderr "error: unsupported command or arguments")

elseif(TEST_CASE STREQUAL "cli_multiple_arguments")

    set(arguments "--version" "--help")
    set(expected_exit_code 1)
    set(expected_stderr "error: unsupported command or arguments")

elseif(TEST_CASE STREQUAL "cli_source_not_supported")

    set(arguments "main.cy")
    set(expected_exit_code 1)
    set(expected_stderr "error: unsupported command or arguments")

else()

    message(FATAL_ERROR "Unknown test case: ${TEST_CASE}")

endif()

# Execute the compiler
execute_process(
    COMMAND "${CURY_COMPILER}" ${arguments}
    RESULT_VARIABLE actual_exit_code
    OUTPUT_VARIABLE actual_stdout
    ERROR_VARIABLE actual_stderr
    TIMEOUT 5
)

# Validate exit code
if(NOT "${actual_exit_code}" STREQUAL "${expected_exit_code}")

    message(FATAL_ERROR
        "Unexpected exit code.\n"
        "Expected: ${expected_exit_code}\n"
        "Actual: ${actual_exit_code}\n"
        "stdout: ${actual_stdout}\n"
        "stderr: ${actual_stderr}"
    )

endif()

# Validate standard output
if(NOT "${expected_stdout}" STREQUAL "")

    string(FIND
        "${actual_stdout}"
        "${expected_stdout}"
        stdout_position
    )

    if(stdout_position EQUAL -1)
        message(FATAL_ERROR
            "Expected stdout content was not found.\n"
            "Expected: ${expected_stdout}\n"
            "Actual: ${actual_stdout}"
        )
    endif()

endif()

# Validate standard error
if(NOT "${expected_stderr}" STREQUAL "")

    string(FIND
        "${actual_stderr}"
        "${expected_stderr}"
        stderr_position
    )

    if(stderr_position EQUAL -1)
        message(FATAL_ERROR
            "Expected stderr content was not found.\n"
            "Expected: ${expected_stderr}\n"
            "Actual: ${actual_stderr}"
        )
    endif()

endif()

# Successful commands should not produce errors
if(expected_exit_code EQUAL 0 AND NOT "${actual_stderr}" STREQUAL "")
    message(FATAL_ERROR "Unexpected stderr: ${actual_stderr}")
endif()

# Failed commands should not produce standard output
if(NOT expected_exit_code EQUAL 0 AND NOT "${actual_stdout}" STREQUAL "")
    message(FATAL_ERROR "Unexpected stdout: ${actual_stdout}")
endif()

message(STATUS "Test passed: ${TEST_CASE}")