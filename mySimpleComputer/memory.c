#include "mySimpleComputer.h"
#include <stdio.h>

static int memory[MEM_SIZE];

int sc_memoryInit(void) {
    for (int i = 0; i < MEM_SIZE; i++) {
        memory[i] = 0;
    }
    return 0;
}

int sc_memorySet(int address, int value) {
    if (address < 0 || address >= MEM_SIZE) {
        sc_regSet(FLAG_OUTMEMORY, 1);
        return -1;
    }

    if (value < -16384 || value > 16383) {  // Убедимся, что значение в пределах 16 бит
        sc_regSet(FLAG_OVERFLOW, 1);
        return -1;
    }

    if (value < 0) {
        value = (1 << 16) + value;  // Храним как дополнительный код
    }

    memory[address] = value;  // Сохраняем в памяти

    modArr[modIndex].address = address;
    modArr[modIndex].value = value;
    modIndex = (modIndex + 1) % MOD_BUFFER_SIZE;
    if (modCount < MOD_BUFFER_SIZE) {
        modCount++;
    }

    return 0;
}

int sc_memoryGet(int address, int *value) {
    if (address < 0 || address >= MEM_SIZE || value == NULL)
        return -1;
    
    *value = memory[address];
    
    // Если число больше 0x7FFF, преобразуем его в отрицательное
    if (*value > 0x7FFF) {
        *value -= (1 << 16);  // Преобразуем в отрицательное число
    }
    
    return 0;
}

int sc_memorySave(const char *filename) {
    if (filename == NULL)
        return -1;

    FILE *fp = fopen(filename, "wb");
    if (fp == NULL)
        return -1;

    size_t count = fwrite(memory, sizeof(int), MEM_SIZE, fp);
    fclose(fp);

    if (count != MEM_SIZE)
        return -1;

    return 0;
}

int sc_memoryLoad(const char *filename) {
    if (filename == NULL)
        return -1;

    FILE *fp = fopen(filename, "rb");
    if (fp == NULL)
        return -1;

    int temp[MEM_SIZE];
    size_t count = fread(temp, sizeof(int), MEM_SIZE, fp);
    fclose(fp);

    if (count != MEM_SIZE)
        return -1;

    for (int i = 0; i < MEM_SIZE; i++) {
        memory[i] = temp[i];
    }

    return 0;
}
