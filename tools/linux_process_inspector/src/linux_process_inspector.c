#include <stdio.h>
#include <dirent.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

static DIR *folder;

static void open_status(const char *pid) {
    char route[sizeof(pid) + 15];
    sprintf(route, "/proc/%s/status", pid);

    FILE *file = fopen(route, "r");
    if (file == NULL) {
        printf("Error opening /proc/%s/status", pid);
        return;
    }

    char line[128];

    char *name = NULL;
    char *ppid = NULL;
    char *state = NULL;

    while (fgets(line, sizeof(line), file) != NULL) {
        const char *separator = strchr(line, ':');
        if (separator == NULL) {
            continue;
        }

        const char *start = separator + 2;
        const char *end = strchr(line, '\n');

        const size_t length = end - start;

        if (strncmp(line, "Name", separator - line) == 0) {
            name = malloc(length + 1);
            strncpy(name, start, length);
            name[length] = '\0';
        }

        if (strncmp(line, "PPid", (separator - line)) == 0) {
            ppid = malloc(length + 1);
            memcpy(ppid, start, length);
            ppid[length] = '\0';
        }

        if (strncmp(line, "State", (separator - line)) == 0) {
            state = malloc(length + 1);
            memcpy(state, start, length);
            state[length] = '\0';
        }

        if (name != NULL && ppid != NULL && state != NULL) {
            break;
        }
    }

    printf(" %s", name);
    printf(" %s", ppid);
    printf(" %s", state);

    // free of the data we already printed
    free(name);
    free(ppid);
    free(state);

    fclose(file);
}

static int check_integer(const struct dirent *entry) {
    for (int i = 0; entry->d_name[i] != '\0'; i++) {
        if (!isdigit(entry->d_name[i])) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    folder = opendir("/proc");
    if (folder == NULL) {
        printf("Error opening /proc");
        return 1;
    }

    const struct dirent *entry = readdir(folder);
    while (entry != NULL) {
        if (entry->d_type != DT_DIR || !check_integer(entry)) {
            entry = readdir(folder);
            continue;
        }

        // PID
        printf("%s", entry->d_name);

        // PPID
        open_status(entry->d_name);

        printf("\n");
        entry = readdir(folder);
    }
}
