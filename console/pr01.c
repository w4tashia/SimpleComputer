#include "mySimpleComputer.h"

int
main (void)
{
  int status, value;

  // Инициализация подсистем SimpleComputer
  sc_memoryInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
  sc_regInit ();

  // Вывод содержимого памяти
  printCells ();

  // Установка флагов (FLAG_IGNORE должен быть определён как FLAG_IGNORE_CLOCK
  // или подобное)
  sc_regSet (FLAG_OVERFLOW, 1);
  sc_regSet (FLAG_DIVZERO, 0);
  sc_regSet (FLAG_OUTMEMORY, 1);
  sc_regSet (FLAG_INVALIDCMD, 0);
  sc_regSet (FLAG_IGNORE, 0);

  printFlags ();

  // Установка и вывод аккумулятора
  status = sc_accumulatorSet (100);
  if (status == 0)
    printAccumulator ();
  else
    printf ("Ошибка установки аккумулятора\n");

  // Установка и вывод счётчика команд
  status = sc_icounterSet (50);
  if (status == 0)
    printCounters ();
  else
    printf ("Ошибка установки счётчика команд\n");

  int encoded;
  int sign = 0, command = 0, operand = 0;

  status = sc_commandEncode (0, 20, 10, &encoded);
  if (status == 0)
    {
      printDecodedCommand (encoded);
    }
  else
    {
      printf ("Ошибка кодирования команды, статус: %d\n", status);
    }

  status = sc_commandDecode (encoded, &sign, &command, &operand);
  if (status == 0)
    {
      printEncodedCommand (sign, command, operand);
    }
  else if (status == -2)
    {
      printf ("Декодирование: неверная команда. Знак: %s, Код: %d\n",
              (sign ? "-" : "+"), encoded);
    }
  else
    {
      printf ("Ошибка декодирования команды, статус: %d\n", status);
    }

  return 0;
}
