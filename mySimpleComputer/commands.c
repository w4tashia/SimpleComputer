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


int sc_commandValidate(int command)
{
    switch (command)
    {
        case 0x00:  // NOP
        case 0x01:  // CPUINFO
        
        case 0x0A:  // READ (10)
        case 0x0B:  // WRITE (11)
        
        case 0x14:  // LOAD (20)
        case 0x15:  // STORE (21)
        
        case 0x1E:  // ADD (30)
        case 0x1F:  // SUB (31)
        case 0x20:  // DIVIDE (32)
        case 0x21:  // MUL (33)
        
        case 0x28:  // JUMP (40)
        case 0x29:  // JNEG (41)
        case 0x2A:  // JZ (42)
        case 0x2B:  // HALT (43)
        
        case 0x33:  // NOT (51)
        case 0x34:  // AND (52)
        case 0x35:  // OR (53)
        case 0x36:  // XOR (54)
        case 0x37:  // JNS (55)
        case 0x38:  // JC (56)
        case 0x39:  // JNC (57)
        case 0x3A:  // JP (58)
        case 0x3B:  // JNP (59)
        case 0x3C:  // CHL (60)
        case 0x3D:  // SHR (61)
        case 0x3E:  // RCL (62)
        case 0x3F:  // RCR (63)
        case 0x40:  // NEG (64)
        case 0x41:  // ADDC (65)
        case 0x42:  // SUBC (66)
        case 0x43:  // LOGLC (67)
        case 0x44:  // LOGRC (68)
        case 0x45:  // RCCL (69)
        case 0x46:  // RCCR (70)
        case 0x47:  // MOVA (71)
        case 0x48:  // MOVR (72)
        case 0x49:  // MOVСA (73)
        case 0x4A:  // MOVСR (74)
        case 0x4B:  // ADDC (75)
        case 0x4C:  // SUBC (76)
            return 0;
            
        default:
            sc_regSet(E, 1);
            return -1;
    }
}