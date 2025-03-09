#include <stdio.h>
#include "mySimpleComputer.h"

int main(void) {
    int status, value;

    sc_memoryInit();
    sc_accumulatorInit();
    sc_icounterInit();
    sc_regInit();
    printf("Установка значений в оперативную память:\n");
    for (int i = 0; i < MEM_SIZE; i += 10) {
        status = sc_memorySet(i, i * 3);
        if (status == 0)
            printCell(i);
        else
            printf("Ошибка установки ячейки %d\n", i);
    }

    status = sc_memorySet(-1, 123);
    printf("Установка значения для недопустимого адреса -1, статус: %d\n", status);

    sc_regSet(FLAG_OVERFLOW, 1);
    sc_regSet(FLAG_DIVZERO, 0);
    sc_regSet(FLAG_OUTMEMORY, 1);
    sc_regSet(FLAG_INVALIDCMD, 0);
    printf("\nФлаги после установки:\n");
    printFlags();

    /* Неккоректные значения */
    status = sc_regSet(16, 1);
    printf("Установка недопустимого флага (16), статус: %d\n", status);

    status = sc_accumulatorSet(100);
    if (status == 0)
        printAccumulator();
    else
        printf("Ошибка установки аккумулятора\n");

    /* Неккоректные значения */
    status = sc_accumulatorSet(100000);
    printf("Установка недопустимого значения аккумулятора, статус: %d\n", status);

    status = sc_icounterSet(50);
    if (status == 0)
        printCounters();
    else
        printf("Ошибка установки счётчика команд\n");

    /* Неккоректные значения */
    status = sc_icounterSet(200);
    printf("Установка недопустимого значения счётчика команд, статус: %d\n", status);

    int encoded;
    status = sc_commandEncode(0, 20, 10, &encoded);
    if (status == 0) {
        printf("\nЗакодированная команда:\n");
        printDecodedCommand(encoded);
    } else {
        printf("Ошибка кодирования команды\n");
    }

    int sign, command, operand;
    status = sc_commandDecode(0, &sign, &command, &operand);
    if (status == 0) {
        printf("\nДекодирование команды из ячейки 0:\n");
        printf("Знак: %s, Команда: %d, Операнд: %d\n", (sign ? "-" : "+"), command, operand);
    } else {
        printf("Ошибка декодирования команды из ячейки 0\n");
    }

    return 0;
}
