set(input "${CMAKE_CURRENT_LIST_DIR}/sample.in")
file(READ "${input}" data)
file(READ "${CMAKE_CURRENT_LIST_DIR}/sample.out" expected)
execute_process(
    COMMAND "${PROGRAM}"
    INPUT_FILE "${input}"
    OUTPUT_VARIABLE actual
    ERROR_VARIABLE errors
    RESULT_VARIABLE status
    TIMEOUT 5
)

# Ignore the platform's line ending, but keep extra spaces and blank lines.
string(REPLACE "\r\n" "\n" actual "${actual}")
string(REPLACE "\r\n" "\n" expected "${expected}")
if(NOT status STREQUAL "0" OR NOT actual STREQUAL expected)
    message(FATAL_ERROR "Exit: ${status}\nExpected: [${expected}]\nActual: [${actual}]\n${errors}")
endif()
message("Input:\n${data}\nAnswer:\n${actual}")
