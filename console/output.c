#include <stdio.h>
#include "mySimpleComputer.h"

/* Вывод содержимого ячейки памяти */
void
printCell (int address)
{
  int value;
  if (sc_memoryGet (address, &value) == 0)
    {
      int sign, command, operand;
      if (sc_commandDecode (value, &sign, &command, &operand) == 0)
        {
          printf ("Ячейка[%03d]: %s %02d %02d\n", address,
                  (sign ? "-" : "+"), command, operand);
        }
      else
        {
          printf ("Ячейка[%03d]: %d\n", address, value);
        }
    }
  else
    {
      printf ("Ячейка[%03d]: ошибка доступа\n", address);
    }
}

/* Вывод состояния флагов */
void
printFlags (void)
{
  int f;
  printf ("Флаги: ");
  f = (flags & FLAG_OVERFLOW) ? 'O' : '_';
  printf ("%c ", f);
  f = (flags & FLAG_DIVZERO) ? 'Z' : '_';
  printf ("%c ", f);
  f = (flags & FLAG_OUTMEMORY) ? 'M' : '_';
  printf ("%c ", f);
  f = (flags & FLAG_INVALIDCMD) ? 'C' : '_';
  printf ("%c\n", f);
}

/* Вывод команды в различных системах счисления */
void
printDecodedCommand (int value)
{
  printf ("Десятичное: %d\n", value);
  printf ("Восьмеричное: %o\n", value);
  printf ("Шестнадцатеричное: %X\n", value);
  printf ("Двоичное: ");
  for (int i = 15; i >= 0; i--)
    {
      printf ("%d", (value >> i) & 1);
    }
  printf ("\n");
}

/* Вывод значения аккумулятора */
void
printAccumulator (void)
{
  printf ("Аккумулятор: %d\n", accumulator);
}

/* Вывод счётчика команд */
void
printCounters (void)
{
  printf ("Счётчик команд: %d\n", icounter);
}
