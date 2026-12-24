cmake_minimum_required(VERSION 3.16)
project(editor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# BUILD
add_executable(build
        src/main.cpp
        src/Image.cpp
)
target_include_directories(build PRIVATE include)
target_compile_options(build PRIVATE -Wall -Wextra -pedantic)

# TESTS
add_executable(tests
        test/test_main.cpp
        src/Image.cpp
)
target_include_directories(tests PRIVATE include)
target_compile_options(tests PRIVATE -Wall -Wextra -pedantic)