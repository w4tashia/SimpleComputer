#include <stdio.h>

#ifndef MYSIMPLECOMPUTER_H
#define MYSIMPLECOMPUTER_H

#define MEM_SIZE 128
#define FLAG_OVERFLOW 1
#define FLAG_DIVZERO 2
#define FLAG_OUTMEMORY 4
#define FLAG_INVALIDCMD 8

/* Статические переменные для флагов, аккумулятора и счётчика команд */
extern int flags;       
extern int accumulator; 
extern int icounter;    

/* Функции работы с памятью */
int sc_memoryInit (void);                  
int sc_memorySet (int address, int value); 
int sc_memoryGet (int address, int *value);
int sc_memorySave (const char *filename);  
int sc_memoryLoad (const char *filename);  

/* Функции работы с регистрами */
int sc_regInit (void);                
int sc_regSet (int flag, int value);  
int sc_regGet (int flag, int *value); 

/* Функции работы с аккумулятором и счётчиком */
int sc_accumulatorInit (void);        
int sc_accumulatorSet (int value);    
int sc_accumulatorGet (int *value);   
int sc_icounterInit (void);           
int sc_icounterSet (int value);       
int sc_icounterGet (int *value);      

/* Функции кодирования/декодирования команд */
int sc_commandEncode (int sign, int command, int operand,
                      int *value);
int sc_commandDecode (int value, int *sign, int *command,
                      int *operand); 
int sc_commandValidate (int command);

/* Функции вывода */
void printCell (int address);          
void printFlags (void);                
void printDecodedCommand (int value);  
void printAccumulator (void);          
void printCounters (void);             

#endif
