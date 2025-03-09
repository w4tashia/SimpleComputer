#include <stdio.h>
#include "mySimpleComputer.h"

/* Кодирование команды: знак, команда и операнд */
int sc_commandEncode(int sign, int command, int operand, int *value) {
    if (value == NULL)
        return -1;
    if (command < 0 || command > 127 || operand < 0 || operand > 127)
        return -1;  // Проверка диапазона команды и операнда
    if (sign != 0 && sign != 1)
        return -1;
    *value = (sign ? 0x8000 : 0) | (command << 7) | operand;
    return 0;
}

/* Декодирование команды: извлечение знака, команды и операнда */
int sc_commandDecode(int value, int *sign, int *command, int *operand) {
    if (sign == NULL || command == NULL || operand == NULL)
        return -1;
    *sign = (value & 0x8000) ? 1 : 0;
    *command = (value >> 7) & 0x7F;
    *operand = value & 0x7F;
    if (sc_commandValidate(*command) != 0)
        return -1;
    return 0;
}

/* Проверка корректности команды */
int sc_commandValidate(int command) {
    switch(command) {
        case 10: case 11: case 20: case 21:
        case 30: case 31: case 32: case 33:
        case 40: case 41: case 42: case 43:
            return 0;
        default:
            return -1;
    }
}
