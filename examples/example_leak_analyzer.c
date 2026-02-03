#include <stdio.h>
#include "leak_analyzer.h"

int main(void) {
    int * ptr = malloc(sizeof(int));
    *ptr = 10;

    printf("data: %d, %p\n", *ptr, ptr);
    free(ptr);
    return 0;
}