# leak_analyzer

A small C library that reports memory allocations that haven't been freed
when the program exits normally. Reports include the source file, line, and
number of bytes requested.

See the [project README](../../README.md) for requirements and build instructions.

## Try it

Open the repository in CLion and run the `example_leak_analyzer` target.
To see a leak report, comment out `free(pc);` in the
[example](examples/example_leak_analyzer.c), then rebuild and run it again.

To build only the example from the repository root after configuring CMake:

```sh
cmake --build build --target example_leak_analyzer
```

## Use it in another CMake project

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

Use `malloc` and `free` as usual. The library tracks calls through the header's
macros and currently supports single-threaded use with `malloc` and `free`.
