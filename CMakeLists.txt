cmake_minimum_required(VERSION 3.16)
project(oop2-projekat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Zajednicki fajlovi za program i testove
set(SOURCES
        headers/image/Image.hpp
        src/image/Image.cpp
        headers/image/PgmIO.hpp
        src/image/PgmIO.cpp
        headers/transformation/Transformation.hpp
        src/transformation/Transformation.cpp
        src/transformation/Invert.cpp
        headers/transformation/Invert.hpp
        src/transformation/Brightness.cpp
        headers/transformation/Brightness.hpp
        src/transformation/Rotate.cpp
        headers/transformation/Rotate.hpp
        src/history/RingBufferIterator.cpp
        headers/history/RingBufferIterator.hpp
        src/history/History.cpp
        headers/history/History.hpp
        src/command/CommandParser.cpp
        headers/command/CommandParser.hpp
)

# PROGRAM
add_executable(editor
        src/main.cpp
        ${SOURCES}
        headers/transformation/Transformation.hpp
        src/transformation/Brightness.cpp
        headers/transformation/Brightness.hpp
        src/transformation/Rotate.cpp
        headers/transformation/Rotate.hpp
        src/transformation/Invert.cpp
        headers/transformation/Invert.hpp
        src/history/RingBuffer.cpp
        headers/history/RingBuffer.hpp
        src/history/RingBufferIterator.cpp
        headers/history/RingBufferIterator.hpp
        src/history/History.cpp
        headers/history/History.hpp
        src/command/CommandParser.cpp
        headers/command/CommandParser.hpp
)
target_include_directories(editor PRIVATE headers)
target_compile_options(editor PRIVATE -Wall -Wextra -pedantic)

# TESTOVI
add_executable(tests
        test_main.cpp
        ${SOURCES}
)
target_include_directories(tests PRIVATE headers)
target_compile_options(tests PRIVATE -Wall -Wextra -pedantic)
target_compile_definitions(tests PRIVATE
        TEST_DATA_DIR="${CMAKE_SOURCE_DIR}/test/data/")