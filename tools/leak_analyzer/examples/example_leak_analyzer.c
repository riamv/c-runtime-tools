#include <stdio.h>
#include <string.h>
#include "leak_analyzer.h"

int main(void) {
    int *ptr = malloc(sizeof(int));
    char *pc = calloc(7, sizeof(char));

    int *tmp = realloc(ptr, 2 * sizeof(int));

    if (tmp != NULL) {
        ptr = tmp;
    }

    free(ptr);
    free(pc);

    return 0;
}