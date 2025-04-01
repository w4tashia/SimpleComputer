#ifndef MYSIMPLECOMPUTER_H
#define MYSIMPLECOMPUTER_H

#include <stdio.h>
#include "myTerm.h"

#define MEM_SIZE 128
#define FLAG_OVERFLOW 1
#define FLAG_DIVZERO 2
#define FLAG_OUTMEMORY 4
#define FLAG_INVALIDCMD 8
#define FLAG_IGNORE 16

extern int flags;
extern int accumulator;
extern int icounter;

// Для логирования изменений памяти:
typedef struct {
    int address;
    int value;
} Modification;

#define MOD_BUFFER_SIZE 5

// Объявляем переменные, определённые в реализации (например, в modifications.c)
extern Modification modArr[MOD_BUFFER_SIZE];
extern int modCount;
extern int modIndex;

int sc_memoryInit(void);
int sc_memorySet(int address, int value);
int sc_memoryGet(int address, int *value);
int sc_memorySave(const char *filename);
int sc_memoryLoad(const char *filename);

int sc_regInit(void);
int sc_regSet(int flag, int value);
int sc_regGet(int flag, int *value);

int sc_accumulatorInit(void);
int sc_accumulatorSet(int value);
int sc_accumulatorGet(int *value);
int sc_icounterInit(void);
int sc_icounterSet(int value);
int sc_icounterGet(int *value);

int sc_commandEncode(int sign, int command, int operand, int *value);
int sc_commandDecode(int value, int *sign, int *command, int *operand);
int sc_commandValidate(int command);

// Функции интерфейса
void drawBox(int startX, int startY, int width, int height, const char *title);
void printCell(int address, enum colors fg, enum colors bg);
void printCells(void);
void printMemory(void);
void printFlags(void);
void printDecodedCommand(int value);
void printEncodedCommand(int sign, int command, int operand);
void printAccumulator(void);
void printCounters(void);
void printTerm(int address, int input);
void printCommand(void);
void printEditableCell(void);
void printInputOutput(void);
void printSelectedCell(int cellIndex);
void printInstructionCounter(void);

// Новые функции для логирования изменений
int my_sc_memorySet(int address, int value);
void remembercells(void);

#endif /* MYSIMPLECOMPUTER_H */