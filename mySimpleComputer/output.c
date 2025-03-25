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
          printf ("%03d %c %02d %02d\n", address, (sign ? '-' : '+'), command,
                  operand);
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
printCells (void)
{
  printf ("\nУстановка значений в оперативную память:\n");
  printf ("\n-----------------------------------------------------------------"
          "-----------------\n");

  int count = 0, value;
  for (int i = 0; i < 128; i++)
    {
      count++;
      if (sc_memoryGet (i, &value) != 0)
        {
          value = 0;
        }
      printf ("+%04X  ", value & 0xFFFF);

      if (count % 12 == 0)
        {
          printf ("\n");
        }
    }
  printf ("\n-----------------------------------------------------------------"
          "-----------------\n");
  printf ("\n");
}

void
printFlags (void)
{
  printf ("--------------------------\n");
  int f;
  printf ("Регистр флагов: ");
  f = (flags & FLAG_OVERFLOW) ? 'P' : '_';
  printf ("%c ", f);
  f = (flags & FLAG_DIVZERO) ? '0' : '_';
  printf ("%c ", f);
  f = (flags & FLAG_OUTMEMORY) ? 'M' : '_';
  printf ("%c ", f);
  f = (flags & FLAG_INVALIDCMD) ? 'E' : '_';
  printf ("%c ", f);
  f = (flags & FLAG_IGNORE) ? 'T' : '_';
  printf ("%c\n", f);
  printf ("--------------------------\n");
  printf ("\n");
}

void
printDecodedCommand (int value)
{
  printf ("----------------------------\n");
  printf ("Закодированная команда:\n");
  printf ("  Десятичное: %d\n", value);
  printf ("  Восьмеричное: %o\n", value);
  printf ("  Шестнадцатеричное: %X\n", value);
  printf ("  Двоичное: ");
  for (int i = 15; i >= 0; i--)
    {
      printf ("%d", (value >> i) & 1);
    }
  printf ("\n");
  printf ("----------------------------\n");
}

void
printEncodedCommand (int sign, int command, int operand)
{
  printf ("\n---------------------------------\n");
  printf ("Декодированная команда:\n");
  printf ("Знак: %s, Команда: %02X, Операнд: %02X\n", (sign ? "-" : "+"), command,
          operand);
  printf ("---------------------------------\n");
}

void
printAccumulator (void)
{
  printf ("--------------------------\n");
  printf ("Аккумулятор: %d\n", accumulator);
  printf ("--------------------------\n");
  printf ("\n");
}

void
printCounters (void)
{
  printf ("--------------------------\n");
  printf ("Счётчик команд: %d\n", icounter);
  printf ("--------------------------\n");
  printf ("\n");
}
