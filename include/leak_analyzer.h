#ifndef LEAK_ANALYZER_H
#define LEAK_ANALYZER_H

#include <stdlib.h>

void * malloc_wrapper(size_t size, const char *file, int line);
void free_wrapper(void *pointer, char *file, int line);
void leak_report(void);

#define malloc(size) malloc_wrapper(size, __FILE__, __LINE__)
#define free(ptr) free_wrapper(ptr, __FILE__, __LINE__)

#endif