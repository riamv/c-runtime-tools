cmake_minimum_required(VERSION 4.3)
project(c_runtime_tools C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

add_executable(c_runtime_tools
        examples/example_leak_analyzer.c
        include/leak_analyzer.h
        src/leak_analyzer.c)
