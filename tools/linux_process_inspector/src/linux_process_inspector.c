#include <stdio.h>
#include <dirent.h>
#include <ctype.h>

static DIR *folder;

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

        printf("%s\n", entry->d_name);
        entry = readdir(folder);
    }
}
