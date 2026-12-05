if(NOT DEFINED CURY_COMPILER)
    message(FATAL_ERROR "Compiler path is required")
endif()

if(NOT EXISTS "${CURY_COMPILER}")
    message(FATAL_ERROR "Compiler executable not found")
endif()

if(NOT DEFINED TEST_CASE)
    message(FATAL_ERROR "Test case is required")
endif()

if(NOT DEFINED SOURCE_FILE)
    message(FATAL_ERROR "Source fixture path is required")
endif()

if(TEST_CASE STREQUAL "cli_tokens_valid")

    set(arguments --tokens "${SOURCE_FILE}")
    set(expected_exit 0)
    set(expected_output "Lexical errors: 0")

elseif(TEST_CASE STREQUAL "cli_tokens_missing_argument")

    set(arguments --tokens)
    set(expected_exit 1)
    set(expected_error "--tokens requires a source file")

elseif(TEST_CASE STREQUAL "cli_tokens_missing_file")

    set(arguments --tokens "${SOURCE_FILE}.missing")
    set(expected_exit 1)
    set(expected_error "Unable to open source file")

elseif(TEST_CASE STREQUAL "cli_tokens_invalid_source")

    set(arguments --tokens "${SOURCE_FILE}")
    set(expected_exit 1)
    set(expected_output "Lexical errors: 1")
    set(expected_error "error[E1001]: unexpected character")

else()

    message(FATAL_ERROR "Unknown test case: ${TEST_CASE}")

endif()

execute_process(
    COMMAND "${CURY_COMPILER}" ${arguments}

    RESULT_VARIABLE actual_exit
    OUTPUT_VARIABLE actual_output
    ERROR_VARIABLE actual_error

    TIMEOUT 5
)

if(NOT "${actual_exit}" STREQUAL "${expected_exit}")

    message(
        FATAL_ERROR
        "Unexpected exit code.\n"
        "Expected: ${expected_exit}\n"
        "Actual: ${actual_exit}\n"
        "Output: ${actual_output}\n"
        "Error: ${actual_error}"
    )

endif()

if(DEFINED expected_output)

    string(
        FIND
        "${actual_output}"
        "${expected_output}"
        output_position
    )

    if(output_position EQUAL -1)

        message(
            FATAL_ERROR
            "Expected output not found: ${expected_output}\n"
            "Actual output: ${actual_output}"
        )

    endif()

endif()

if(DEFINED expected_error)

    string(
        FIND
        "${actual_error}"
        "${expected_error}"
        error_position
    )

    if(error_position EQUAL -1)

        message(
            FATAL_ERROR
            "Expected error not found: ${expected_error}\n"
            "Actual error: ${actual_error}"
        )

    endif()

else()

    if(NOT "${actual_error}" STREQUAL "")

        message(
            FATAL_ERROR
            "Unexpected stderr output: ${actual_error}"
        )

    endif()

endif()

if(TEST_CASE STREQUAL "cli_tokens_valid")

    foreach(required_token IN ITEMS
        "FN"
        "LET"
        "IDENTIFIER"
        "INTEGER"
        "TRUE"
        "FALSE"
        "EOF"
    )

        string(
            FIND
            "${actual_output}"
            "${required_token}"
            token_position
        )

        if(token_position EQUAL -1)

            message(
                FATAL_ERROR
                "Missing expected token: ${required_token}"
            )

        endif()

    endforeach()

endif()

message(STATUS "${TEST_CASE}: Passed")