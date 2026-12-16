#include <stdio.h>
#include <sys/file.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "list.h"

DEF_LIST(LCh, char, lch)
DEF_LIST(LLCh, LCh*, llch)

int
processBtn(LCh *btn, int val)
{
    char num_str[10];
    int i;

    if (strncmp(btn->items, "oct", 3) == 0) {
        sprintf(num_str, "%o", val);
        val = atoi(num_str);
    } else if (strncmp(btn->items, "bksp", 4) == 0) {
        val /= 10;
    } else if (btn->items[0] == '/') {
        val /= atoi(btn->items + 1);
    } else if (btn->items[0] == '*') {
        val *= atoi(btn->items + 1);
    } else if (btn->len >= 3 && strncmp(btn->items + 1, "->", 2) == 0) {
        sprintf(num_str, "%d", val);
        for (i = 0; i < strlen(num_str); i++)
            if (num_str[i] == btn->items[0])
                num_str[i] = btn->items[3];
        val = atoi(num_str);
    } else {
        val = val * 10 + atoi(btn->items);
    }

    return val;
}

void
processBtns(LLCh *btns, int count, int val, bool *record, int *sum)
{
    int i;

    if (!record[val])
        *sum += val;
    else if (record[val] >= count + 1)
        return;

    record[val] = count + 1;

    if (count == 0)
        return;

    for (i = 0; i < btns->len; i++)
        processBtns(btns, count - 1, processBtn(btns->items[i], val), record, sum);
}

int
main()
{
    LLCh *btns;
    LCh *btn;
    FILE *fp;
    char ch;
    int i, ret, count;
    bool record[100000];

    count = 3;
    btns = initLLCh();
    memset(record, 0, 100000 * sizeof(bool));

    fp = fopen("input.txt", "r");
    btn = initLCh();
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '[' || ch == ' ')
            continue;
        if (ch == ']') {
            llchPush(btns, btn);
            btn = initLCh();
            continue;
        }
        lchPush(btn, ch);
    }

    for (i = 0; i < btns->len; i++)
        printf("btn: %s\n", btns->items[i]->items);

    ret = 0;
    processBtns(btns, count, 0, record, &ret);

    printf("%d\n", ret);

    return 0;
}



