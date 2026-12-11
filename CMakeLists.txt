cmake_minimum_required(VERSION 3.22)

project(c_runtime_tools LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_subdirectory(tools/leak_analyzer)
add_subdirectory(tools/hex_dump)
add_subdirectory(tools/linux_process_inspector)
