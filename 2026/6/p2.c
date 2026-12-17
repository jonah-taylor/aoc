#include <stdio.h>
#include <sys/file.h>
#include <string.h>

#include "list.h"

DEF_LIST(LCh, char, lch)
DEF_LIST(LLCh, LCh*, llch)

bool
isTree(LLCh *lns, int row, int col)
{
    if (row < 0 || row >= lns->len) return false;
    if (col >= lns->items[0]->len) return false;
    return lns->items[row]->items[col] == '#';
}

int
getSquares(LLCh *lns, int y1, int x1, int rows, int cols)
{
    int squares = 0;
    int dx, dy;

    for (dx = 1; x1 + dx < cols; dx++) {
        for (dy = 0; y1 - dy >= 0; dy++) {
            if (isTree(lns, y1 - dy, x1 + dx)
                    && isTree(lns, y1 + dx, x1 + dy)
                    && isTree(lns, y1 + dx - dy, x1 + dx + dy))
                squares++;
        }
    }

    return squares;
}

int main(void)
{
    LLCh *lns;
    LCh *ln;
    FILE *fp;
    int squares, ln_i, i, rows, cols;
    char ch;

    squares = 0;
    ln_i = 0;
    lns = initLLCh(); 

    // create grid
    fp = fopen("input.txt", "r");
    ln = initLCh();
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') {
            ln_i++;
            llchPush(lns, ln);
            ln = initLCh();
        } else {
            lchPush(ln, ch);
        }
    }
    rows = lns->len;
    cols = lns->items[0]->len;

    for (ln_i = 0; ln_i < rows; ln_i++) {
        for (i = 0; i < cols; i++) {
            if (isTree(lns, ln_i, i)) {
                squares += getSquares(lns, ln_i, i, rows, cols);
            }
        }
    }

    // free grid
    for (i = 0; i < lns->len; i++)
        freeLCh(lns->items[i]);
    freeLLCh(lns);

    printf("%d\n", squares);

    return squares;
}
