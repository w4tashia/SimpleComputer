#include "mySimpleComputer.h"
#include "myTerm.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

Modification modArr[MOD_BUFFER_SIZE];
int modCount = 0;
int modIndex = 0;

void checkOutputIsTerminal() {
    if (!isatty(fileno(stdout))) {
        fprintf(stderr, "Ошибка: вывод должен быть направлен в терминал.\n");
        exit(1);
    }
}

void checkTerminalSize() {
    int rows, cols;
    if (mt_getscreensize(&rows, &cols) == -1) {
        fprintf(stderr, "Ошибка: не удалось получить размер экрана.\n");
        exit(1);
    }
    const int minRows = 25, minCols = 80;
    if (rows < minRows || cols < minCols) {
        fprintf(stderr, "Ошибка: размер экрана слишком мал. Требуется минимум %dx%d.\n", minRows, minCols);
        exit(1);
    }
}

int main(void) {
    checkOutputIsTerminal();
    checkTerminalSize();

    mt_clrscr();

    sc_memoryInit();
    sc_accumulatorInit();
    sc_icounterInit();
    sc_regInit();

    sc_memorySet(0, 32766);
    sc_memorySet(1, 1245);
    sc_memorySet(2, 424);
    sc_memorySet(3, 1);
    sc_memorySet(4, 555);
    sc_memorySet(5, -1488);
    sc_memorySet(6, 12);
    sc_memorySet(7, 444);
    sc_memorySet(8, 666);
    sc_memorySet(9, 1111);

    printMemory();

    printFlags();

    if (sc_accumulatorSet(100) == 0)
        printAccumulator();
    else
        printf("Ошибка установки аккумулятора\n");

    if (sc_icounterSet(50) == 0)
        printCounters();
    else
        printf("Ошибка установки счётчика команд\n");

    int encoded;
    int sign = 0, command = 0, operand = 0;

    if (sc_commandEncode(0, 20, 10, &encoded) == 0)
        printDecodedCommand(encoded);
    else
        printf("Ошибка кодирования команды, статус: %d\n", encoded);

    if (sc_commandDecode(encoded, &sign, &command, &operand) == 0)
        printEncodedCommand(sign, command, operand);
    else if (sc_commandDecode(encoded, &sign, &command, &operand) == -2)
        printf("Декодирование: неверная команда. Знак: %s, Код: %d\n", (sign ? "-" : "+"), encoded);
    else
        printf("Ошибка декодирования команды\n");

    remembercells();

    mt_setdefaultcolor();
    mt_gotoXY(30, 1);

    return 0;
}
