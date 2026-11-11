# c-runtime-tools

I started this project to learn C by building small tools for inspecting
programs and data.

## Tools

| Tool | Type | Description |
| --- | --- | --- |
| `leak_analyzer` | C library | Reports memory allocations that haven't been freed at exit.|
| `hex_dump` | Command-line tool | Displays a file's bytes in hexadecimal alongside their offsets.  |

## Leak analyzer

- A C compiler with C11 support
- CMake 4.3 or later

### Try it

Open the repository in CLion and run `example_leak_analyzer`. To see a leak
report, comment out `free(pc);` in the
[example](tools/leak_analyzer/examples/example_leak_analyzer.c), then rebuild
and run it again.

### Use it in another CMake project

Place this repository in `vendor/c-runtime-tools` inside your project. Add
these lines to your `CMakeLists.txt` after defining your executable, replacing
`my_program` with your target name:

```cmake
add_subdirectory(vendor/c-runtime-tools)
target_link_libraries(my_program PRIVATE leak_analyzer)
```

Include the header in each `.c` file where you want to track allocations:

```c
#include "leak_analyzer.h"
```

Use `malloc` and `free` as usual. The analyzer reports outstanding allocations
when the program exits normally, including the file, line, and number of bytes
requested. It tracks calls through the header's macros and currently supports
single-threaded use with `malloc` and `free`.

## Feedback

If you find a bug or have a suggestion, feel free to open an issue. Feedback
helps me learn and improve the project.