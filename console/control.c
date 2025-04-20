#include "control.h"
#include "myTerm.h"
#include "../myReadkey/myReadkey.h"
#include "mySimpleComputer.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

void moveCursorUp(void) {
    if (currentCellIndex < MEM_COLS)
        currentCellIndex += MEM_COLS * 12;
    else
        currentCellIndex -= MEM_COLS;
}

void moveCursorDown(void) {
    if (currentCellIndex >= MEM_COLS * 12)
        currentCellIndex %= MEM_COLS;
    else
        currentCellIndex += MEM_COLS;
}

void moveCursorLeft(void) {
    if (currentCellIndex % MEM_COLS == 0)
        currentCellIndex += MEM_COLS - 1;
    else
        --currentCellIndex;
}

void moveCursorRight(void) {
    if (currentCellIndex % MEM_COLS == MEM_COLS - 1)
        currentCellIndex -= MEM_COLS - 1;
    else
        ++currentCellIndex;
}

static void drawBuffer(int row, int col, char *buffer, int pos) {
    mt_gotoXY(row, col);
    for (int i = 0; i < 6; i++) {
        if (i == pos) {
            mt_setbgcolor(WHITE);
            mt_setfgcolor(BLACK);
        }
        putchar(buffer[i]);
        mt_setbgcolor(BLACK);
        mt_setfgcolor(YELLOW);
    }
    fflush(stdout);
}

static void inplaceEdit(int row, int col, int *value_ptr, int min_val, int max_val, int width, bool hasSign, bool writeToMemory) {
    int orig = *value_ptr;
    char buffer[8] = {0};

    if (hasSign)
        snprintf(buffer, sizeof(buffer), "%+0*d", width, orig);
    else
        snprintf(buffer, sizeof(buffer), "%0*d", width, orig);

    int pos = 0;
    bool editing = true;
    enum keys key;

    drawBuffer(row, col, buffer, pos);

    while (editing) {
        rk_readkey(&key);
        switch (key) {
            case KEY_LEFT:
                pos = (pos + width - 1) % width;
                break;
            case KEY_RIGHT:
                pos = (pos + 1) % width;
                break;
            case KEY_UP:
            case KEY_DOWN: {
                int dir = (key == KEY_UP ? +1 : -1);
                if (hasSign && pos == 0) {
                    buffer[0] = (buffer[0] == '+' ? '-' : '+');
                } else {
                    char c = buffer[pos];
                    if (c >= '0' && c <= '9') {
                        int digit = c - '0';
                        digit = (digit + dir + 10) % 10;
                        buffer[pos] = '0' + digit;
                    }
                }
                break;
            }

            case KEY_ENTER: {
                int newval;
                sscanf(buffer, "%d", &newval);

                if (newval >= min_val && newval <= max_val) {
                    *value_ptr = newval;
                    if (writeToMemory) {
                        sc_memorySet(currentCellIndex, *value_ptr);
                    }
                } else {
                    sc_regSet(P, 1);
                }

                editing = false;
                break;
            }

            case KEY_ESC:
                editing = false;
                break;

            default:
                break;
        }

        drawBuffer(row, col, buffer, pos);
    }

    mt_setbgcolor(BLACK);
    mt_setfgcolor(WHITE);
}



void enterEditMode(void) {
    int tmp;
    if (sc_memoryGet(currentCellIndex, &tmp) != 0) return;
    int row = 3 + (currentCellIndex / MEM_COLS);
    int col = 2 + (currentCellIndex % MEM_COLS) * 6;
    inplaceEdit(row, col, &tmp, -16384, 16383, 6, true, true);

}


void editAccumulator(void) {
    int acc;
    if (sc_accumulatorGet(&acc) != 0) return;
    inplaceEdit(2, 82, &acc, -16384, 16383, 5, true, false);

    sc_accumulatorSet(acc);
}

void editInstructionCounter(void) {
    int ticks;
    if (sc_tickGet(&ticks) != 0) return;
    inplaceEdit(5, 83, &ticks, 0, 99, 2, false, false);

    sc_tickSet(ticks);
}


void loadMemoryFromFile(void) {
    char filename[128];

    rk_mytermrestore();

    mt_gotoXY(30, 1);
    printf("Load file: ");
    fflush(stdout);

    if (scanf("%127s", filename) == 1) {
        sc_memoryLoad(filename);
    }

    rk_mytermregime(0, 0, 1, 0, 1);

    mt_clrscr();
}

void saveMemoryToFile(void) {
    char filename[128];

    rk_mytermrestore();

    mt_gotoXY(30, 1);
    printf("Save file: ");
    fflush(stdout);

    if (scanf("%127s", filename) == 1) {
        sc_memorySave(filename);
    }

    rk_mytermregime(0, 0, 1, 0, 1);

    mt_clrscr();
}
