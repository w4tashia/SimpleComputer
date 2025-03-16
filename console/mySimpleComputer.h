#ifndef MYSIMPLECOMPUTER_H
#define MYSIMPLECOMPUTER_H

#define MEM_SIZE 128
#define FLAG_OVERFLOW 1
#define FLAG_DIVZERO 2
#define FLAG_OUTMEMORY 4
#define FLAG_INVALIDCMD 8

/* Статические переменные для флагов, аккумулятора и счётчика команд */
extern int flags;       // Флаги (переменная для флагов состояния)
extern int accumulator; // Аккумулятор
extern int icounter;    // Счётчик команд

/* Функции работы с памятью */
int sc_memoryInit (void);                   // Инициализация памяти
int sc_memorySet (int address, int value);   // Установка значения в память
int sc_memoryGet (int address, int *value);  // Получение значения из памяти
int sc_memorySave (const char *filename);    // Сохранение памяти в файл
int sc_memoryLoad (const char *filename);    // Загрузка памяти из файла

/* Функции работы с регистрами */
int sc_regInit (void);                // Инициализация флагов
int sc_regSet (int flag, int value);   // Установка флага
int sc_regGet (int flag, int *value);  // Получение значения флага

/* Функции работы с аккумулятором и счётчиком */
int sc_accumulatorInit (void);         // Инициализация аккумулятора
int sc_accumulatorSet (int value);     // Установка значения аккумулятора
int sc_accumulatorGet (int *value);    // Получение значения аккумулятора
int sc_icounterInit (void);            // Инициализация счётчика команд
int sc_icounterSet (int value);        // Установка значения счётчика команд
int sc_icounterGet (int *value);       // Получение значения счётчика команд

/* Функции кодирования/декодирования команд */
int sc_commandEncode (int sign, int command, int operand,
                      int *value); // Кодирование команды
int sc_commandDecode (int value, int *sign, int *command,
                      int *operand); // Декодирование команды
int sc_commandValidate (int command); // Проверка корректности команды

/* Функции вывода */
void printCell (int address);          // Вывод содержимого ячейки памяти
void printFlags (void);                // Вывод состояния флагов
void printDecodedCommand (int value);  // Вывод команды в разных системах счисления
void printAccumulator (void);          // Вывод значения аккумулятора
void printCounters (void);             // Вывод счётчика команд

#endif /* MYSIMPLECOMPUTER_H */
