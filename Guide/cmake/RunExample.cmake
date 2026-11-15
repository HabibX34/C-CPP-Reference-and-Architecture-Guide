if(NOT DEFINED EXAMPLE OR NOT DEFINED CASE_DIRECTORY)
    message(FATAL_ERROR "EXAMPLE and CASE_DIRECTORY are required")
endif()
file(MAKE_DIRECTORY "${CASE_DIRECTORY}")
string(RANDOM LENGTH 16 ALPHABET 0123456789abcdef run_id)
set(work "${CASE_DIRECTORY}/run-${run_id}")
file(MAKE_DIRECTORY "${work}")
if(EXISTS "${CASE_DIRECTORY}/assets")
    file(COPY "${CASE_DIRECTORY}/assets/" DESTINATION "${work}")
endif()
set(input_option)
if(DEFINED INPUT_FILE)
    list(APPEND input_option INPUT_FILE "${INPUT_FILE}")
endif()
execute_process(
    COMMAND "${EXAMPLE}" ${ARGUMENTS}
    WORKING_DIRECTORY "${work}"
    ${input_option}
    RESULT_VARIABLE status
    OUTPUT_VARIABLE output
    ERROR_VARIABLE errors
    TIMEOUT 15
)
if(NOT "${status}" STREQUAL "0")
    message(FATAL_ERROR "Example returned ${status}\n${output}\n${errors}")
endif()
if(DEFINED EXPECTED_STDOUT AND NOT "${output}" STREQUAL "${EXPECTED_STDOUT}")
    message(FATAL_ERROR "Unexpected stdout\n${output}")
endif()
if(DEFINED EXPECTED_STDERR AND NOT "${errors}" STREQUAL "${EXPECTED_STDERR}")
    message(FATAL_ERROR "Unexpected stderr\n${errors}")
endif()

file(REMOVE_RECURSE "${work}")
