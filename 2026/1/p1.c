#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "sys/file.h"

static int rankings[10000];
static int counts[10000];

static int cmpCounts(const void *idx1, const void *idx2) {
    return counts[*(const int *)idx2] - counts[*(const int *)idx1];
}

int main() {
    char num_str[10];
    int total;
    int idx;
    FILE *fp;

    fp = fopen("input.txt", "r");
    idx = 0;

    while (fgets(num_str, sizeof(num_str), fp) != NULL) {
        counts[atoi(num_str)]++;
    }

    memset(counts, sizeof(counts), 0);
    for (idx = 0; idx < sizeof(rankings) / sizeof(int); idx++) {
        rankings[idx] = idx;
    }

    qsort(rankings, sizeof(rankings) / sizeof(int), sizeof(int), cmpCounts);

    total = 1;
    for (idx = 0; idx < 3; idx++) {
        printf("%d\n", rankings[idx]);
        total *= rankings[idx];
    }
    printf("\n");
    printf("%d\n", total);

    return 0;
}
