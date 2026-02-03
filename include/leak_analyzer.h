#include <stdio.h>
#include <stdlib.h>

void * malloc_wrapper(size_t size, char* file, int line) {
    printf("Info:\n  Size: %zu\n  File: %s\n  Line: %d\n", size, file, line);
    return malloc(size);
}

#define malloc(size) malloc_wrapper(size, __FILE__, __LINE__)