cmake_minimum_required(VERSION 3.16)
project(oop2-projekat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Zajednicki fajlovi za program i testove
set(SOURCES
        include/Image.hpp
        src/Image.cpp
        include/PgmIO.hpp
        src/PgmIO.cpp
)

# PROGRAM
add_executable(editor
        src/main.cpp
        ${SOURCES}
)
target_include_directories(editor PRIVATE include)
target_compile_options(editor PRIVATE -Wall -Wextra -pedantic)

# TESTOVI
add_executable(tests
        test_main.cpp
        ${SOURCES}
)
target_include_directories(tests PRIVATE include)
target_compile_options(tests PRIVATE -Wall -Wextra -pedantic)
target_compile_definitions(tests PRIVATE
        TEST_DATA_DIR="${CMAKE_SOURCE_DIR}/test/data/")