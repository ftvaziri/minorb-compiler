if(NOT DEFINED PROGRAM OR NOT DEFINED OUTPUT_DIR)
    message(FATAL_ERROR "PROGRAM and OUTPUT_DIR must be provided")
endif()

file(REMOVE_RECURSE "${OUTPUT_DIR}")
file(MAKE_DIRECTORY "${OUTPUT_DIR}")

execute_process(
    COMMAND "${PROGRAM}"
    WORKING_DIRECTORY "${OUTPUT_DIR}"
    RESULT_VARIABLE run_result
    OUTPUT_VARIABLE stdout
    ERROR_VARIABLE stderr
)

if(NOT run_result EQUAL 0)
    message(FATAL_ERROR "minorb exited with code ${run_result}\nstdout:\n${stdout}\nstderr:\n${stderr}")
endif()

set(html_file "${OUTPUT_DIR}/output.html")
if(NOT EXISTS "${html_file}")
    message(FATAL_ERROR "Expected output.html was not generated")
endif()

file(READ "${html_file}" html)
foreach(expected IN ITEMS
    "<!DOCTYPE html>"
    "<pre><code>"
    "class=\"function\""
    "class=\"keyword\""
    "class=\"type\""
    "class=\"variable\""
    "class=\"literal\""
)
    string(FIND "${html}" "${expected}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "Generated HTML is missing expected content: ${expected}")
    endif()
endforeach()

message(STATUS "Smoke test passed: executable ran and expected HTML was generated")
