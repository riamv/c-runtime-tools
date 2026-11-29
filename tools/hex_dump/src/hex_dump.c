#include <stdio.h>
#include <stdlib.h>

static char hex[] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};

static void show_data(const unsigned char byte[], const int length) {
    for (int i = 0; i <= length; i++) {
        printf("%c", byte[i]);
    }

    printf("%*s  ", 16 - length, "");

    for (int i = 0; i <= length; i++) {
        const int high_nibble = byte[i] / 16;
        const int low_nibble = byte[i] % 16;

        printf("%c%c ", hex[high_nibble], hex[low_nibble]);
    }
    printf("\n");
}

int main(const int argc, char *argv[]) {
    if (argc != 2) {
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file");
        return 1;
    }

    unsigned char byte[16];
    int byte_index;
    int i = 0;

    while ((byte_index = fgetc(file)) != EOF) {
        byte[i] = (unsigned char)byte_index;
        if (i == 15) {
            show_data(byte, i);
            i = 0;
            continue;
        }

        i++;
    }

    if (i > 0) {
        show_data(byte, i - 1);
    }
}