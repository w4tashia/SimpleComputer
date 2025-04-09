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
    sc_memorySet(20, 32766);
    sc_memorySet(1, 1488);
    sc_memorySet(2, 12121);
    sc_memorySet(3, 1);
    sc_memorySet(4, 555);
    sc_memorySet(5, 118);
    sc_memorySet(6, 12);
    sc_memorySet(7, 444);
    sc_memorySet(8, 666);
    sc_memorySet(9, -1488);


    int encoded;
    int sign = 0, command = 0, operand = 0;

    // sc_commandEncode(0, 20, 10, &encoded);
    // printDecodedCommand(encoded);

    // if (sc_commandEncode(0, 20, 10, &encoded) == 0)
    //     printDecodedCommand(encoded);
    // else
    //     printf("Ошибка кодирования команды, статус: %d\n", encoded);

    // if (sc_commandDecode(encoded, &sign, &command, &operand) == 0)
        // printEncodedCommand(sign, command, operand);
    // else if (sc_commandDecode(encoded, &sign, &command, &operand) == -2)
    //     printf("Декодирование: неверная команда. Знак: %s, Код: %d\n", (sign ? "-" : "+"), encoded);
    // else
    //     printf("Ошибка декодирования команды\n");

    

    while (1) {
        processKeyInput();

        printMemory();
        printFlags();
        printDecodedCommand();
        remembercells();


        if (sc_accumulatorSet(100) == 0)
            printAccumulator();
        else
            printf("Ошибка установки аккумулятора\n");

        printEncodedCommand();

        printCounters();

        // printEditableCell();

        usleep(1);
        
    }

    mt_setdefaultcolor();
    mt_gotoXY(30, 1);

    return 0;
}
