# leak_analyzer

A small C library that reports memory allocations that haven't been freed
when the program exits normally. Reports include the source file, line, and
number of bytes requested.

## Build

First, configure the project from the repository root as described in the
[project README](../../README.md#build). To build only the library, run:

```sh
cmake --build build --target leak_analyzer
```

## Try it

To try the library, build the example target. This also builds the library:

```sh
cmake --build build --target example_leak_analyzer
```

For a single-configuration build on Linux, run the example from the repository root:

```sh
./build/tools/leak_analyzer/example_leak_analyzer
```

To see a leak report, comment out `free(pc);` in the
[example](examples/example_leak_analyzer.c), then rebuild and run it again.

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
