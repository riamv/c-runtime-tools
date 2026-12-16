#include "leak_analyzer.h"
#include <stdio.h>
#include <stdlib.h>

#undef malloc
#undef free
#undef realloc

struct leak_log {
    void *pointer;
    const char *file;
    int line;
    size_t size;
    struct leak_log *next;
};

static struct leak_log *head = NULL;
static int report_registered = 0;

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

    if (report_registered == 0 && atexit(leak_report) == 0) {
        report_registered = 1;
    }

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

    free(pointer);
}

void realloc_wrapper(void *pointer, const size_t size) {
    struct leak_log *current = head;

    while (current != NULL) {
        if (current->pointer != pointer) {
            current = current->next;
            continue;
        }

        break;
    }

    const void *r_position = realloc(pointer, size);
    if (r_position == NULL) {
        return;
    }

    current->size = size;
    current->pointer = pointer;
}

void leak_report(void) {
    const struct leak_log *current = head;

    if (current == NULL) {
        printf("No leaks detected");
        return;
    }

    while (current != NULL) {
        printf("Leak in: %s:%d - %zu bytes\n", current->file, current->line, current->size);
        current = current->next;
    }
}