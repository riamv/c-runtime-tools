#include <stdio.h>
#include <string.h>
#include "leak_analyzer.h"

int main(void) {
    int * ptr = malloc(sizeof(int));
    *ptr = 10;

    char * pc = malloc(7);
    strcpy(pc, "hello!");

    printf("data: %d, %p\n\n", *ptr, ptr);

    realloc(ptr, 7);
    free(ptr);

    printf("data: %s, %p\n\n", pc, pc);
    free(pc);
    return 0;
}