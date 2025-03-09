#include <stdio.h>
#include "mySimpleComputer.h"

int flags = 0;

/* Инициализация флагов */
int sc_regInit(void) {
    flags = 0;
    return 0;
}

/* Установка значения флага */
int sc_regSet(int flag, int value) {
    if (flag != FLAG_OVERFLOW && flag != FLAG_DIVZERO &&
        flag != FLAG_OUTMEMORY && flag != FLAG_INVALIDCMD)
        return -1;
    if (value != 0 && value != 1)
        return -1;
    if (value)
        flags |= flag;
    else
        flags &= ~flag;
    return 0;
}

/* Получение значения флага */
int sc_regGet(int flag, int *value) {
    if (value == NULL)
        return -1;
    if (flag != FLAG_OVERFLOW && flag != FLAG_DIVZERO &&
        flag != FLAG_OUTMEMORY && flag != FLAG_INVALIDCMD)
        return -1;
    *value = (flags & flag) ? 1 : 0;
    return 0;
}
