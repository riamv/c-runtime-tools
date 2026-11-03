#include "leak_analyzer.h"
#include <stdio.h>
#include <stdlib.h>

#undef malloc
#undef free

struct leak_log {
    void *pointer;
    const char *file;
    int line;
    size_t size;
    struct leak_log *next;
};

static struct leak_log *head = NULL;

void * malloc_wrapper(const size_t size, const char *file, const int line) {
    void *m_position = malloc(size);
    if (m_position == NULL) {
        return NULL;
    }

    struct leak_log *log = malloc(sizeof *log);
    if (log == NULL) {
        free(m_position);
        return NULL;
    }

    *log = (struct leak_log) {
        .pointer = m_position,
        .file = file,
        .line = line,
        .size = size,
        .next = head
    };

    head = log;
    
    printf("malloc() detected:\n  Size: %zu\n  Position: %p\n  Source: %s:%d\n\n", size, m_position, file, line);
    
    return m_position;
}

void free_wrapper(void *pointer, char *file, const int line) {
    struct leak_log *current = head;
    struct leak_log *previous = NULL;

    while (current != NULL) {
        if (current->pointer != pointer) {
            previous = current;
            current = current->next;
        } else {
            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            break;
        }
    }

    printf("free() detected:\n Position: %p\n  Source: %s:%d\n\n", pointer, file, line);
    free(pointer);
}