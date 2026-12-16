#include <stdio.h>
#include <sys/file.h>
#include <string.h>

#include "list.h"

DEF_LIST(LCh, char, lch)
DEF_LIST(LLCh, LCh*, llch)

int
processLn(LCh *ln)
{
    int i, count;
    char *pat;

    pat = malloc(ln->len * sizeof(char));
    for (count = 1; count < ln->len; count++) {
        // refresh pattern
        for (i = 0; i < ln->len; i++)
            pat[i] = '?';
        // fill pattern
        for (i = 0; i < ln->len; i++) {
            if (pat[i % count] != ln->items[i] && ln->items[i] != '?') {
                if (pat[i % count] != '?')
                    break;
                else
                    pat[i % count] = ln->items[i];
            }
        }
        if (i == ln->len) return count;
    }
    return count;
}

int
processLns(LLCh *lns)
{
    int count, i, x;
    count = 0;
    for (i = 0; i < lns->len; i++) {
        x = processLn(lns->items[i]);
        printf("%d\n", x);
        count += x;
    }
    return count;
}

int
main()
{
    LLCh *lns;
    LCh *ln;
    FILE *fp;
    char ch;
    int ret;

    lns = initLLCh();

    fp = fopen("input.txt", "r");
    ln = initLCh();
    while ((ch = fgetc(fp)) != EOF) {
        if (ch != '\n') {
            lchPush(ln, ch);
        }
    }
    llchPush(lns, ln);

    ret = processLns(lns);

    printf("%d\n", ret);

    return 0;
}
