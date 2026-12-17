#include <stdio.h>
#include <sys/file.h>
#include <string.h>

#include "include/list.h"

DEF_LIST(LCh, char, lch)
DEF_LIST(LLCh, LCh*, llch)
DEF_LIST(LI, int, li)
DEF_LIST(LLI, LI*, lli)

LLI*
parseWirings(LLCh *lns)
{
    LLI *lli;
    LI *li;
    LCh *ln;
    int n, num_i, ln_i, ch_i;

    lli = initLLI();
    for (ln_i = 0; ln_i < lns->len; ln_i++) {
        ln = lns->items[ln_i];
        num_i = 0;
        ch_i = 0;

        // get idx from first number
        while (ch_i < ln->len && ln->items[ch_i] != ' ') {
            num_i = num_i * 10 + (ln->items[ch_i] - '0');
            ch_i++;
        }

        li = initLI();
        // load idx with the following numbers
        n = 0;
        for (ch_i = ch_i + 1; ch_i < ln->len; ch_i++) {
            if (ln->items[ch_i] == ' ') {
                liPush(li, n);
                n = 0;
            } else {
                n = n * 10 + (ln->items[ch_i] - '0');
            }
        }
        if (n > 0)
            liPush(li, n);

        // put idx with list into wirings
        if (lli->len <= num_i)
            lliResz(lli, num_i + 1);
        lli->items[num_i] = li;
    }

    return lli;
}

LLI*
createGrid(LLI *ws)
{
    LLI *grid;
    LI *row, *w;
    LI *used;
    int wsidx, t, widx, idx, ridx, cidx;

    grid = initLLI();
    used = initLI();
    row = initLI();
    liResz(used, ws->len);

    // get corner
    for (wsidx = 0; wsidx < ws->len; wsidx++)
        if (ws->items[wsidx] && ws->items[wsidx]->len == 2) break;
    liPush(row, wsidx);
    used->items[wsidx] = 1;
    w = ws->items[wsidx];
    t = wsidx;

    // fill top row
    for (widx = 0; widx < w->len; widx++) {
        idx = w->items[widx];
        if ((ws->items[idx]->len == 3
                || ws->items[idx]->len == 2)
                && !used->items[idx]) {
            liPush(row, idx);
            used->items[idx] = 1;
            if (ws->items[idx]->len == 2) break;
            w = ws->items[idx];
            widx = -1;
        }
    }
    lliPush(grid, row);

    // fill first col
    w = ws->items[t];
    ridx = 0;
    for (widx = 0; widx < w->len; widx++) {
        idx = w->items[widx];
        if ((ws->items[idx]->len == 3
                || ws->items[idx]->len == 2)
                && !used->items[idx]) {
            lliPush(grid, initLI());
            ridx++;
            liPush(grid->items[ridx], idx);
            used->items[idx] = 1;
            if (ws->items[idx]->len == 2) break;
            w = ws->items[idx];
            widx = -1;
        }
    }

    // fill grid
    for (ridx = 1; ridx < grid->len; ridx++) {
        row = grid->items[ridx];
        for (cidx = 1; cidx < grid->items[0]->len; cidx++) {
            w = ws->items[row->items[cidx - 1]];
            for (widx = 0; widx < w->len; widx++) {
                idx = w->items[widx];
                if (!used->items[idx]
                        && liHas(ws->items[grid->items[ridx - 1]->items[cidx]], idx)) {
                    liPush(row, idx);
                    used->items[idx] = 1;
                    break;
                }
            }
        }
    }

    freeLI(used);
    return grid;
}

int
getGridCenter(LLI *grid)
{
    int rows, cols;
    rows = grid->len;
    if (rows < 1) return -1;
    cols = grid->items[0]->len;
    return grid->items[rows / 2]->items[cols / 2];
}

int main(void)
{
    LLI *wirings, *grid;
    LLCh *lns;
    LCh *ln;
    FILE *fp;
    int ch, i, ans;

    lns = initLLCh(); 

    // create grid
    fp = fopen("data/inputf.txt", "r");
    ln = initLCh();
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') {
            llchPush(lns, ln);
            ln = initLCh();
        } else {
            lchPush(ln, ch);
        }
    }
    if (ln->len > 0) {
        llchPush(lns, ln);
        ln = initLCh();
    }
    freeLCh(ln);
/*
    for (i = 0; i < lns->len; i++) {
            (int)lns->items[i]->len,
            lns->items[i]->items
        );
    }
*/

    wirings = parseWirings(lns);
    grid = createGrid(wirings);
    ans = getGridCenter(grid);

    printf("%d\n", ans);

    for (i = 0; i < lns->len; i++)
        freeLCh(lns->items[i]);
    freeLLCh(lns);

    for (i = 0; i < wirings->len; i++)
        if (wirings->items[i])
            freeLI(wirings->items[i]);
    freeLLI(wirings);

    for (i = 0; i < grid->len; i++)
        freeLI(grid->items[i]);
    freeLLI(grid);

    return 0;
}



