#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "sys/file.h"

static int rankings[10000];
static int flat_ranks[10000];
static int counts[10000];

static int cmpCounts(const void *idx1, const void *idx2) {
    return counts[*(const int *)idx2] - counts[*(const int *)idx1];
}

int main() {
    char num_str[10];
    int total;
    int idx, len;
    FILE *fp;

    fp = fopen("input.txt", "r");
    idx = 0;

    for (idx = 0; idx < sizeof(rankings) / sizeof(int); idx++) {
        rankings[idx] = idx;
        counts[idx] = 0;
    }

    while (fgets(num_str, sizeof(num_str), fp) != 0)
        if (atoi(num_str) != 0)
            counts[atoi(num_str)]++;

    fclose(fp);

    qsort(rankings, sizeof(rankings) / sizeof(int), sizeof(int), cmpCounts);

    len = 0;
    for (idx = 0; idx < sizeof(rankings) / sizeof(int); idx++) {
        if (counts[rankings[idx]] != 0) {
            flat_ranks[len++] = rankings[idx];
        }
    }

    total = 1;
    for (idx = len - 1; idx > len - 4; idx--) {
        printf("%d\n", rankings[idx]);
        total *= rankings[idx];
    }
    printf("\n");
    printf("%d\n", total);

    return 0;
}
