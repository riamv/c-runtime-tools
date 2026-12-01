#include <stdio.h>
#include <stdlib.h>

static char hex[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
static int BYTES_PER_LINE = 16;
static unsigned int global_byte_index = 0;

static void show_data(const unsigned char byte[], const unsigned int length) {
    // OFFSET
    // TO DO: change decimal to hex
    printf("%08d", global_byte_index);

    // Jump
    printf("%*s", 3, "");

    // TEXT VALUE
    for (int y = 0; y < length; y++) {
        if (byte[y] <= 31 || byte[y] >= 127) {
            printf(".");
            continue;
        }
        printf("%c", byte[y]);
    }

    // Jump
    printf("%*s", 2 + (BYTES_PER_LINE - length), "");

    // HEX VALUE
    for (int z = 0; z < length; z++) {
        const int high_nibble = byte[z] / 16;
        const int low_nibble = byte[z] % 16;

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
        byte[i] = (unsigned char) byte_index;
        if (i == 15) {
            show_data(byte, i);
            i = 0;
            global_byte_index = global_byte_index + BYTES_PER_LINE;
            continue;
        }

        i++;
    }

    if (i > 0) {
        show_data(byte, i);
    }
}
