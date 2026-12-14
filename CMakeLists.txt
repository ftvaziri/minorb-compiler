
cmake_minimum_required(VERSION 3.20)

project(minorb LANGUAGES CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Source files
add_executable(minorb
    main.cpp
    src/lexer/Lexer.cpp
    src/parser/AstPrinter.cpp
    src/parser/Parser.cpp
    src/highlighter/Highlighter.cpp
    src/highlighter/AnsiRenderer.cpp
    src/highlighter/HtmlRenderer.cpp
)

target_include_directories(minorb PRIVATE
    src/lexer
    src/parser
    src/highlighter
)

# Automated smoke test
enable_testing()
add_test(
    NAME minorb_smoke_test
    COMMAND ${CMAKE_COMMAND}
        -DPROGRAM=$<TARGET_FILE:minorb>
        -DOUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-output
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke_test.cmake
)