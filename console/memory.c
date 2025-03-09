#include <stdio.h>
#include "mySimpleComputer.h"

static int memory[MEM_SIZE];

/* Инициализация ячейки */
int sc_memoryInit(void) {
    for (int i = 0; i < MEM_SIZE; i++) {
        memory[i] = 0;
    }
    return 0;
}

/* Установка значения в ячейку памяти */
int sc_memorySet(int address, int value) {
    if (address < 0 || address >= MEM_SIZE)
        return -1;
    if (value < -0x7FFF || value > 0x7FFF)
        return -1;
    memory[address] = value;
    return 0;
}

/* Получение значения из ячейки памяти */
int sc_memoryGet(int address, int *value) {
    if (address < 0 || address >= MEM_SIZE || value == NULL)
        return -1;
    *value = memory[address];
    return 0;
}

/* Сохранение состояния памяти в файл */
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

/* Загрузка состояния памяти из файла */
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
