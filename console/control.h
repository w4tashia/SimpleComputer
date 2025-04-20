#ifndef CONTROL_H
#define CONTROL_H

#include "mySimpleComputer.h"

extern int currentCellIndex;

int parseBuffer (const char *buffer, int *value);

void moveCursorUp (void);
void moveCursorDown (void);
void moveCursorLeft (void);
void moveCursorRight (void);

void enterEditMode (void);
void editAccumulator (void);
void editInstructionCounter (void);

void loadMemoryFromFile (void);
void saveMemoryToFile (void);

void printCommandList (void);
void printCPUcache (void);

#endif