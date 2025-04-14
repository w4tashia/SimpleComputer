#include "mySimpleComputer.h"
#include "myTerm.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

Modification modArr[MOD_BUFFER_SIZE];
int modCount = 0;
int modIndex = 0;

int main(void) {
    checkOutputIsTerminal();
    checkTerminalSize();

    mt_clrscr();

    sc_memoryInit();
    sc_accumulatorInit();
    sc_icounterInit();
    sc_regInit();

    sc_memorySet(0, -1);
    // sc_memorySet(20, 322766);
    sc_memorySet(1, 1488);
    sc_memorySet(2, 12121);
    sc_memorySet(3, 1);
    sc_memorySet(4, 555);
    sc_memorySet(5, 118);
    sc_memorySet(6, 12);
    sc_memorySet(7, 444);
    // sc_memorySet(811, 666);
    sc_memorySet(9, -1488);
    
    while (1) {
        processKeyInput();

        printMemory();
        printFlags();
        printDecodedCommand();
        remembercells();


        if (sc_accumulatorSet(16383) == 0)
            printAccumulator();
        else
            printf("Ошибка установки аккумулятора\n");

        printEncodedCommand();

        printCounters();

        printEditableCell();

        usleep(1);
        
    }

    mt_setdefaultcolor();
    mt_gotoXY(30, 1);

    return 0;
}
