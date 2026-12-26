cmake_minimum_required(VERSION 3.16)
project(oop2-projekat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(editor
        src/main.cpp
        src/image/Image.cpp
        src/image/PgmIO.cpp
        src/transformation/Transformation.cpp
        src/transformation/Invert.cpp
        src/transformation/Brightness.cpp
        src/transformation/Rotate.cpp
        src/history/RingBuffer.cpp
        src/history/RingBufferIterator.cpp
        src/history/History.cpp
        src/command/CommandParser.cpp
)
target_include_directories(editor PRIVATE headers)
target_compile_options(editor PRIVATE -Wall -Wextra -pedantic)