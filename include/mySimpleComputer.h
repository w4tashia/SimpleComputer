#ifndef MYSIMPLECOMPUTER_H
#define MYSIMPLECOMPUTER_H

#include "myTerm.h"
#include <stdio.h>

#define MEM_SIZE 128
#define P 1
#define O 2
#define M 4
#define T 8
#define E 16

#define MEM_ROWS 13
#define MEM_COLS 10

extern int flags;
extern int accumulator;
extern int accumulator_initialized;
extern int icounter;
extern int tick_counter;

typedef struct
{
  int address;
  int value;
} Modification;

#define MOD_BUFFER_SIZE 5

extern Modification modArr[MOD_BUFFER_SIZE];
extern int modCount;
extern int modIndex;

void printCPUcache (void); // Объявление функции

int sc_memoryInit (void);
int sc_memorySet (int address, int value);
int sc_memoryGet (int address, int *value);
int sc_memorySave (const char *filename);
int sc_memoryLoad (const char *filename);
int sc_regInit (void);
int sc_regSet (int flag, int value);
int sc_regGet (int flag, int *value);
int sc_accumulatorInit (void);
int sc_accumulatorSet (int value);
int sc_accumulatorGet (int *value);
int sc_icounterInit (void);
int sc_icounterSet (int value);
int sc_icounterGet (int *value);
int sc_tickGet (int *value);
int sc_tickSet (int value);
void sc_remembercellsinit (void);

int mt_getch (void);
void drawBox (int startX, int startY, int width, int height,
              const char *title);
void printCell (int address, enum colors fg, enum colors bg);
void printCells (void);
void printMemory (void);
void printCounters (void);
int fromTwosComplement15 (int raw);
void printDecodedCommand (void);
void printEncodedCommand (void);
void printEditableCell (void);
void printFlags (void);
void printCommandList (void);
void printCPUcache (void);
int sc_commandValidate (int command);
int sc_commandDecode (int value, int *sign, int *command, int *operand);
int sc_commandEncode (int command, int operand, int *value);
void printCommandList (void);
void printCPUcache (void);

void printAccumulator (void);

void remembercells (void);

void checkOutputIsTerminal ();
void checkTerminalSize ();
void processKeyInput ();

int *sc_get_line (int index);

#endif /* MYSIMPLECOMPUTER_H */