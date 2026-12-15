# linux_process_inspector

A command-line tool that reads Linux `/proc` and prints a snapshot of the
visible processes. Each row shows the PID, process name, parent PID (PPID),
state, and proportional set size (PSS). PSS counts private resident memory
in full and divides the cost of shared resident pages among the processes
that map them.

## Build

Use Linux or a Linux distribution in WSL with `/proc` mounted. First,
configure the project from the repository root as described in the
[project README](../../README.md#build). To build only the inspector, run:

```sh
cmake --build build --target linux_process_inspector
```

## Usage

With the build above, run from the repository root to list processes:

```sh
./build/tools/linux_process_inspector/linux_process_inspector
```

| Option | Effect |
| --- | --- |
| `-p PID`, `--pid PID` | Show a single process. |
| `-m`, `--maps` | Print the virtual memory mappings below each process row. |

For example, inspect the current shell and its memory mappings:

```sh
./build/tools/linux_process_inspector/linux_process_inspector --pid "$$" --maps
```

Each mapping row shows the start and end addresses in hexadecimal, the
virtual size in decimal kB, permissions, and a path or label.
Mappings with an empty path appear as `[anonymous]`.

If a process exits during the scan or permissions prevent access, the
affected fields can show `N/A`.
