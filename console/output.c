#include "mySimpleComputer.h"


void
printCell (int address)
{
  int value;
  if (sc_memoryGet (address, &value) == 0)
    {
      int sign, command, operand;
      if (sc_commandDecode (value, &sign, &command, &operand) == 0)
        {
          printf ("%s %02d %02d\n", address, (sign ? "-" : "+"),
                  command, operand);
        }
      else
        {
          printf ("%d ", value);
        }
    }
  else
    {
      printf ("Ячейка[%03d]: ошибка доступа\n", address);
    }
}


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


void
printAccumulator (void)
{
  printf ("Аккумулятор: %d\n", accumulator);
}


void
printCounters (void)
{
  printf ("Счётчик команд: %d\n", icounter);
}
