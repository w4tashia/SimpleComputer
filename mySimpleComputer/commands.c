#include "mySimpleComputer.h"

int sc_commandEncode(int command, int operand, int *value)
{
    if (value == NULL) 
        return -1;
    if (command < 0 || command > 127 || operand < 0 || operand > 127) 
        return -1;

    *value = (command << 7) | operand;
    return 0;
}

int sc_commandDecode(int value, int *command, int *operand)
{
    if (command == NULL || operand == NULL) 
        return -1;

    *command = (value >> 7) & 0x7F;
    *operand = value & 0x7F;

    if (sc_commandValidate(*command) != 0) 
        return -2;

    return 0;
}



int
sc_commandValidate (int command)
{
  switch (command)
    {
    case 10:
    case 11:
    case 20:
    case 21:
    case 30:
    case 31:
    case 32:
    case 33:
    case 40:
    case 41:
    case 42:
    case 43:
        return 0;
    default:
        // sc_regSet(E, 1);
        return -1;
    }
}
