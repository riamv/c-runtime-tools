# c-runtime-tools

I started this project to learn C by building small tools for inspecting
programs and data.

## Tools

| Tool | Type | Description |
| --- | --- | --- |
| [leak_analyzer](tools/leak_analyzer/README.md) | C library | Reports memory allocations that haven't been freed at exit. |
| [hex_dump](tools/hex_dump/README.md) | Command-line tool | Displays hexadecimal offsets, text, and byte values. |

## Requirements

- A C compiler with C11 support
- CMake 4.3 or later

## Build

Run these commands from the repository root:

```sh
cmake -S . -B build
cmake --build build
```

You can also open the repository in CLion and select the target you want to
build and run. Each tool's README contains its usage instructions.

## Feedback

If you find a bug or have a suggestion, feel free to open an issue. Feedback
helps me learn and improve the project.
