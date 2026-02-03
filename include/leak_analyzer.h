#include <stdio.h>
#include <stdlib.h>

void * test(size_t size) {
    printf("Info:\nSize: %zu\nFile: %s\nLine: %d\n", size, __FILE__, __LINE__);
    return malloc(size);
}

#define malloc(size) test(size)