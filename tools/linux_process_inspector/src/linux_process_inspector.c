#include <stdio.h>
#include <dirent.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

static DIR *folder;

static const char *parameter_pid = NULL;
static int parameter_maps = 0;

static void get_pss(const char *pid) {
    char route[strlen(pid) + 20];
    sprintf(route, "/proc/%s/smaps_rollup", pid);

    FILE *file = fopen(route, "r");
    if (file == NULL) {
        printf("  %s", "N/A");
        return;
    }

    char line[128];

    while (fgets(line, sizeof(line), file) != NULL) {
        const char *separator = strchr(line, ':');
        if (separator == NULL) {
            continue;
        }

        if (strncmp(line, "Pss", separator - line) == 0) {
            const char *start = separator;

            for (int i = 1; isspace(separator[i]); i++) {
                start = (separator + 1) + i;
            }

            const char *end = strchr(line, '\n');
            if (end == NULL) {
                continue;
            }

            const size_t length = end - start;

            char pss[length + 1];
            strncpy(pss, start, length);
            pss[length] = '\0';

            printf("  %s", pss);

            break;
        }
    }

    fclose(file);
}

static int get_status(const char *pid) {
    int result = 0;
    char route[strlen(pid) + 14];
    sprintf(route, "/proc/%s/status", pid);

    FILE *file = fopen(route, "r");
    if (file == NULL) {
        printf("  %-16s  %-7s  %-14s", "N/A", "N/A", "N/A");
        return 0;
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
        if (end == NULL) {
            continue;
        }

        const size_t length = end - start;

        if (strncmp(line, "Name", separator - line) == 0) {
            name = malloc(length + 1);
            if (name == NULL) {
                perror("malloc");
                result = 1;
                goto cleanup_status;
            }

            strncpy(name, start, length);
            name[length] = '\0';
        }

        if (strncmp(line, "PPid", (separator - line)) == 0) {
            ppid = malloc(length + 1);
            if (ppid == NULL) {
                perror("malloc");
                result = 1;
                goto cleanup_status;
            }

            memcpy(ppid, start, length);
            ppid[length] = '\0';
        }

        if (strncmp(line, "State", (separator - line)) == 0) {
            state = malloc(length + 1);
            if (state == NULL) {
                perror("malloc");
                result = 1;
                goto cleanup_status;
            }

            memcpy(state, start, length);
            state[length] = '\0';
        }

        if (name != NULL && ppid != NULL && state != NULL) {
            break;
        }
    }

    // display data
    printf("  %-16s", name == NULL ? "N/A" : name);
    printf("  %-7s", ppid == NULL ? "N/A" : ppid);
    printf("  %-14s", state == NULL ? "N/A" : state);

    // free of the data we already printed
cleanup_status:
    free(name);
    free(ppid);
    free(state);
    fclose(file);
    return result;
}

static void get_maps(const char *pid) {
    char route[strlen(pid) + 12];
    sprintf(route, "/proc/%s/maps", pid);

    FILE *file = fopen(route, "r");
    if (file == NULL) {
        printf("  %-16s  %-7s  %-14s", "N/A", "N/A", "N/A");
        return;
    }

    printf("\n\n  %-16s  %-16s  %-20s  %-5s  %s\n", "START", "END", "SIZE (kB)", "PERMS", "PATH");

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        unsigned long start;
        unsigned long end;
        char perms[5];
        char path[128] = "";
        const int result = sscanf(line, "%lx-%lx %4s %*s %*s %*s %127[^\n]", &start, &end, perms, path);

        if (result < 3) {
            continue;
        }

        printf("  %-16lx  %-16lx  %-20.3f %5s  %s\n", start, end, (double) (end - start) / 1000.0, perms,
               path[0] == '\0' ? "[anonymous]" : path);
    }

    fclose(file);
}

static int show_data(const char *pid) {
    // PID
    printf("%-7s", pid);

    // Name, PPID, State
    if (get_status(pid) != 0) {
        return 1;
    }

    // PSS
    get_pss(pid);

    // maps
    if (parameter_maps) {
        get_maps(pid);
    }

    printf("\n");

    return 0;
}

static int check_integer_dirent(const struct dirent *entry) {
    for (int i = 0; entry->d_name[i] != '\0'; i++) {
        if (!isdigit(entry->d_name[i])) {
            return 0;
        }
    }
    return 1;
}

static int check_integer_char(const char *entry) {
    if (entry[0] == '\0') {
        return 0;
    }

    for (int i = 0; entry[i] != '\0'; i++) {
        if (!isdigit(entry[i])) {
            return 0;
        }
    }
    return 1;
}

int main(const int argc, char *argv[]) {
    int result = 0;

    folder = opendir("/proc");
    if (folder == NULL) {
        perror("opendir /proc");
        return 1;
    }

    // Check parameters
    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "--pid") == 0 || strcmp(argv[i], "-p") == 0) {
                if (argv[i+1] == NULL || !check_integer_char(argv[i+1])) {
                    fprintf(stderr, "Error: --pid requires a valid numeric PID.\n");
                    result = 1;
                    goto cleanup_main;
                }

                i++;
                parameter_pid = argv[i];
            } else if (strcmp(argv[i], "--maps") == 0 || strcmp(argv[i], "-m") == 0) {
                parameter_maps = 1;
            } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
                printf("  -p, --pid <id>    Show information for the specified PID only.\n");
                printf("  -m, --maps        Include memory mappings in the output.\n");

                goto cleanup_main;
            }
        }
    }

    // Header
    printf("%-7s  %-16s  %-7s  %-14s  %s\n", "PID", "NAME", "PPID", "STATE", "PSS");

    // Show individual pid
    if (parameter_pid != NULL) {
        result = show_data(parameter_pid);

        goto cleanup_main;
    }

    const struct dirent *entry = readdir(folder);

    // Default case
    while (entry != NULL) {
        if (entry->d_type != DT_DIR || !check_integer_dirent(entry)) {
            entry = readdir(folder);
            continue;
        }

        if (show_data(entry->d_name) != 0) {
            result = 1;
            goto cleanup_main;
        }

        entry = readdir(folder);
    }

cleanup_main:
    closedir(folder);
    return result;
}
