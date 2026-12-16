#include "leak_analyzer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef malloc
#undef calloc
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

void *alloc_wrapper(const size_t size, size_t nmemb, const char *file, const int line, const char *function) {
    void *alloc_position;

    if (strcmp(function, "malloc") == 0) {
        alloc_position = malloc(size);
    } else if (strcmp(function, "calloc") == 0) {
        alloc_position = calloc(nmemb, size);
    } else {
        printf("%s", function);
        return NULL;
    }


    if (alloc_position == NULL) {
        return NULL;
    }

    struct leak_log *log = malloc(sizeof *log);
    if (log == NULL) {
        free(alloc_position);
        return NULL;
    }

    *log = (struct leak_log){
        .pointer = alloc_position,
        .file = file,
        .line = line,
        .size = strcmp(function, "calloc") == 0 ? nmemb * size : size,
        .next = head
    };

    head = log;

    if (report_registered == 0 && atexit(leak_report) == 0) {
        report_registered = 1;
    }

    return alloc_position;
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

void *realloc_wrapper(void *pointer, const size_t size, const char *file, const int line) {
    if (pointer == NULL) {
        return alloc_wrapper(size, 0, file, line, "malloc");
    }

    struct leak_log *current = head;
    while (current != NULL && current->pointer != pointer) {
        current = current->next;
    }

    void *r_position = realloc(pointer, size);
    if (r_position != NULL && current != NULL) {
        current->pointer = r_position;
        current->size = size;
    }

    return r_position;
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
