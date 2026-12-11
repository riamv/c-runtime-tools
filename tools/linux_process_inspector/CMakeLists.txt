add_executable(linux_process_inspector
        src/linux_process_inspector.c
)

target_compile_definitions(linux_process_inspector PRIVATE _DEFAULT_SOURCE)