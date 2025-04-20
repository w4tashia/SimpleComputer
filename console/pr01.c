#include "mySimpleComputer.h"
#include "myTerm.h"
#include "../myReadkey/myReadkey.h"
#include "control.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

Modification modArr[MOD_BUFFER_SIZE];
int modCount = 0;
int modIndex = 0;

int main(void) {
    enum keys key;

    rk_mytermsave();

    checkOutputIsTerminal();
    checkTerminalSize();

    mt_clrscr();

    sc_memoryInit();
    sc_accumulatorInit();
    sc_icounterInit();
    sc_regInit();

    while (1) {
        mt_gotoXY(1, 1);

        rk_mytermregime(0, 0, 1, 0, 1);

        printMemory();
        printFlags();
        printCommandList();
        printCPUcache();
        printDecodedCommand();
        remembercells();
        printAccumulator();
        printEncodedCommand();
        printCounters();
        printEditableCell();
       
        if (rk_readkey(&key) == 0) {
            switch (key) {
                case KEY_ESC:
                    rk_mytermrestore();
                    mt_setdefaultcolor();
                    mt_clrscr();
                    return 0;
    
                case KEY_UP:
                    moveCursorUp();
                    break;
    
                case KEY_DOWN:
                    moveCursorDown();
                    break;
    
                case KEY_LEFT:
                    moveCursorLeft();
                    break;
    
                case KEY_RIGHT:
                    moveCursorRight();
                    break;
    
                case KEY_ENTER:
                    enterEditMode();
                    break;
    
                case KEY_F5:
                    editAccumulator();
                    break;
    
                case KEY_F6:
                    editInstructionCounter();
                    break;
    
                case KEY_L:
                    loadMemoryFromFile();
                    break;
    
                case KEY_S:
                    saveMemoryToFile();
                    break;
    
                case KEY_I:
                    sc_memoryInit();
                    sc_accumulatorInit();
                    sc_icounterInit();
                    sc_regInit();
                    break;
    
                default:
                    break;
            }
        }
        usleep(1);
    }
    
    return 0;
}
