# hex_dump

A command-line tool that reads a file in binary mode and displays up to
16 bytes per line, with:

- An eight-digit hexadecimal offset, starting at zero.
- A text column, replacing bytes outside printable ASCII with `.`.
- The hexadecimal value of each byte.

The final line shows any remaining bytes. Empty files produce no output.

## Build

First, configure the project from the repository root as described in the
[project README](../../README.md#build). To build only `hex_dump`, run:

```sh
cmake --build build --target hex_dump
```

## Usage

Pass exactly one argument: the path to the file you want to inspect.
Quote paths that contain spaces.

For a single-configuration CMake build, run from the repository root:

```sh
./build/tools/hex_dump/hex_dump "path/to/file.bin"
```

On Windows with PowerShell:

```powershell
.\build\tools\hex_dump\hex_dump.exe "C:\path\to\file.bin"
```

With a multi-configuration generator, the executable is in a configuration
subdirectory such as `Debug`.

For example, a file containing `ABC` with no trailing newline produces:

```text
00000000   ABC               41 42 43
```

The program returns exit code `1` if the argument count is incorrect or the
file cannot be opened.
