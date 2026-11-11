add_library(leak_analyzer STATIC
        src/leak_analyzer.c
)

target_include_directories(leak_analyzer PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(example_leak_analyzer
        examples/example_leak_analyzer.c
)

target_link_libraries(example_leak_analyzer PRIVATE
        leak_analyzer
)