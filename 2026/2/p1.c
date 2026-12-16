#include "stdio.h"
#include "string.h"
#include "sys/file.h"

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

int main() {
    int curr, next;
    int dist;
    FILE *fp;

    dist = 0;
    curr = 'r';
    fp = fopen("input.txt", "r");
    while ((next = fgetc(fp)) != EOF && colToVal(next) != -1) {
        printf("%c\n", next);
        if (colToVal(next) <= colToVal(curr)) {
            dist += 6 - colToVal(curr) + colToVal(next);
        } else {
            dist += colToVal(next) - colToVal(curr);
        }
        curr = next;
    }
    fclose(fp);

    printf("%d\n", dist);

    return 0;
}
