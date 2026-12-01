# hex_dump

A command-line tool that reads a file in binary mode and displays up to
16 bytes per line, with:

- An eight-digit hexadecimal offset, starting at zero.
- A text column, replacing bytes outside printable ASCII with `.`.
- The hexadecimal value of each byte.

The final line shows any remaining bytes. Empty files produce no output.

## Build

See the [project README](../../README.md) for requirements and configuration.
To build only this tool from the repository root after configuring CMake:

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
subdirectory such as `Debug`. In CLion, select the `hex_dump` target and set
the file path in the run configuration's program arguments.

For example, a file containing `ABC` with no trailing newline produces:

```text
00000000   ABC               41 42 43
```

The program returns exit code `1` if the argument count is incorrect or the
file cannot be opened.
