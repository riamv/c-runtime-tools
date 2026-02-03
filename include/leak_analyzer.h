#include <stdio.h>
#include <stdlib.h>

#define malloc(size) test(size)

void * test(size_t size) {
    printf("Info:\nSize: %zu\nFile: %s\nLine: %d\n", size, __FILE__, __LINE__);
    return 0;
}