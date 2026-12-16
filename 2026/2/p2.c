#include "stdio.h"
#include "string.h"
#include "sys/file.h"

static int color_counts[6];

int colToVal(char color) {
    switch (color) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
    return -1;
}

char valToCol(int val) {
    switch (val) {
        case 0: return 'r';
        case 1: return 'o';
        case 2: return 'y';
        case 3: return 'g';
        case 4: return 'b';
        case 5: return 'v';
    }
    return 0;
}

int main() {
    int ch, i;
    int dist, buf_len;
    int curr, next;
    char buf[100000];
    FILE *fp;

    memset(&color_counts, 6 * sizeof(int), 0);

    dist = 0;
    curr = 'r';
    fp = fopen("input.txt", "r");
    while ((ch = fgetc(fp)) != EOF && colToVal(ch) != -1)
        color_counts[colToVal(ch)]++;
    fclose(fp);
    printf("filled buf\n");

    for (i = 0; i < 6; i++) {
        printf("%d\n", (6 - i) % 6);
        while (color_counts[(6 - i) % 6] > 0) {
            buf[buf_len++] = valToCol((6 - i) % 6);
            color_counts[(6 - i) % 6]--;
        }
    }
    printf("filled counts\n");

    for (i = 0; i < buf_len; i++) {
        next = i;
        if (colToVal(buf[next]) <= colToVal(buf[curr]))
            dist += 6 - colToVal(buf[curr]) + colToVal(buf[next]);
        else
            dist += colToVal(buf[next]) - colToVal(buf[curr]);
        curr = next;
    }

    printf("%d\n", dist);

    return 0;
}
