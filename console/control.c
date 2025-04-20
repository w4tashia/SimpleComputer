#include "control.h"
#include "myTerm.h"
#include "../myReadkey/myReadkey.h"
#include <stdio.h>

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

void enterEditMode(void) {
    int value;
    mt_gotoXY(30,1);
    printf("Edit memory: ");
    fflush(stdout);
    int n = rk_readvalue(&value, 50);
    if (n > 0) {
        sc_memorySet(currentCellIndex, value);
    }
    mt_clrscr();
}

void editAccumulator(void) {
    int value;
    mt_gotoXY(30,1);
    printf("Edit accumulator: ");
    fflush(stdout);
    int n = rk_readvalue(&value, 50);
    if (n > 0) {
        sc_accumulatorSet(value);
    }
    mt_clrscr();
}

void editInstructionCounter(void) {
    int value;
    mt_gotoXY(30,1);
    printf("Edit instruction counter: ");
    fflush(stdout);
    int n = rk_readvalue(&value, 50);
    if (n > 0) {
        sc_icounterSet(value);
    }
    mt_clrscr();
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
