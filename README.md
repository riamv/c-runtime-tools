# c-runtime-tools

I started this project to learn C by building small tools for inspecting
programs and data.

## Tools

| Tool | Type | Description |
| --- | --- | --- |
| [leak_analyzer](tools/leak_analyzer/README.md) | C library | Reports memory allocations that haven't been freed at exit. |
| [hex_dump](tools/hex_dump/README.md) | Command-line tool | Displays hexadecimal offsets, text, and byte values. |
| [linux_process_inspector](tools/linux_process_inspector/README.md) | Command-line tool | Lists Linux processes and shows their memory usage and optional memory maps. |

## Requirements

- A C compiler with C11 support
- CMake 3.22 or later

## Build

Configure the project from the repository root:

```sh
cmake -S . -B build
```

To build all targets, run:

```sh
cmake --build build
```

To build and run a single tool, follow its README in the [tools table](#tools).

## Feedback

If you find a bug or have a suggestion, feel free to open an issue. Feedback
helps me learn and improve the project.
