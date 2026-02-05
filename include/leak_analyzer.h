#include <stdio.h>
#include <stdlib.h>

void * malloc_wrapper(size_t size, char* file, int line) {
    int * m_position = malloc(size);
    
    printf("malloc() detected:\n  Size: %zu\n  Position: %p\n  Source: %s:%d\n\n", size, m_position, file, line);
    
    return m_position;
}

void * free_wrapper(void *pointer, char* file, int line) {
    printf("free() detected:\n  Size: %zu\n  Position: %p\n  Source: %s:%d\n\n", sizeof(*pointer), pointer, file, line);
    free(pointer);
}

#define malloc(size) malloc_wrapper(size, __FILE__, __LINE__)
#define free(ptr) free_wrapper(ptr, __FILE__, __LINE__)