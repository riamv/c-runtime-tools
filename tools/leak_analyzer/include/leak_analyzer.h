#ifndef LEAK_ANALYZER_H
#define LEAK_ANALYZER_H

#include <stdlib.h>

void *alloc_wrapper(size_t size, size_t nmemb, const char *file, int line, const char *func);
void free_wrapper(void *pointer, char *file, int line);
void *realloc_wrapper(void *pointer, size_t size);
void leak_report(void);

#define malloc(size) alloc_wrapper(size, 0, __FILE__, __LINE__, "malloc")
#define free(ptr) free_wrapper(ptr, __FILE__, __LINE__)
#define realloc(ptr, size) realloc_wrapper(ptr, size)
#define calloc(nmemb, size) alloc_wrapper(size, nmemb, __FILE__, __LINE__, "calloc")

#endif