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

typedef struct {
    int address;
    int value;
} Modification;

#define MOD_BUFFER_SIZE 5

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

int mt_getch(void);
void drawBox(int startX, int startY, int width, int height, const char *title);
void printCell(int address, enum colors fg, enum colors bg);
void printCells(void);
void printMemory(void);
void printCounters(void);
int fromTwosComplement15(int raw);
void printDecodedCommand(void);
void printEncodedCommand(void);
void printEditableCell(void);
void printFlags(void);

void printAccumulator(void);

void remembercells(void);

void checkOutputIsTerminal();
void checkTerminalSize();
void processKeyInput();

#endif /* MYSIMPLECOMPUTER_H */