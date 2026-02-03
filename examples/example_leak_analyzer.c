#include <stdio.h>
#include "leak_analyzer.h"

int main(void) {
    int * ptr = malloc(sizeof(int));

    free(ptr);
    return 0;
}