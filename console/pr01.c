#include "mySimpleComputer.h"

int
main (void)
{
  int status;

  sc_memoryInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
  sc_regInit ();

  sc_memorySet (0, 32766);
  sc_memorySet (1, 1245);
  sc_memorySet (2, 424);
  sc_memorySet (3, 1);
  sc_memorySet (4, 555);
  sc_memorySet (5, 1488);
  sc_memorySet (6, 12);
  sc_memorySet (7, 444);
  sc_memorySet (8, 666);
  sc_memorySet (9, 1111);
  sc_memorySet (9, 32768);
  
  printCells ();

  printFlags ();

  status = sc_accumulatorSet (100);
  if (status == 0)
    printAccumulator ();
  else
    printf ("Ошибка установки аккумулятора\n");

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
