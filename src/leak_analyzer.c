#include "leak_analyzer.h"
#include <stdio.h>
#include <stdlib.h>

#undef malloc
#undef free

void * malloc_wrapper(size_t size, char* file, int line) {
    int * m_position = malloc(size);
    
    printf("malloc() detected:\n  Size: %zu\n  Position: %p\n  Source: %s:%d\n\n", size, m_position, file, line);
    
    return m_position;
}

void free_wrapper(void *pointer, char* file, int line) {
    printf("free() detected:\n  Size: %zu\n  Position: %p\n  Source: %s:%d\n\n", sizeof(*pointer), pointer, file, line);
    free(pointer);
}