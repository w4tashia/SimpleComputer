#include "control.h"
#include "control_unit.h"
#include "myBigChars.h"
#include "myCache.h"
#include "myReadkey.h"
#include "mySimpleComputer.h"
#include "myTerm.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

Modification modArr[MOD_BUFFER_SIZE];

int modCount = 0;
int modIndex = 0;

int t_value;

int
main (void)
{
  enum keys key;

  rk_mytermsave ();

  checkOutputIsTerminal ();
  checkTerminalSize ();

  mt_clrscr ();

  sc_memoryInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
  sc_regInit ();

  cache_init ();

  sc_tickSet (0);

  cache_write (1000, 12);

  while (1)
    {
      mt_gotoXY (1, 1);

      if (!t_value)
        {
          rk_mytermregime (0, 0, 0, 0, 1);
        }
      else
        {
          rk_mytermregime (0, 0, 1, 0, 1);
        }
      printMemory ();
      printFlags ();
      printCommandList ();
      printDecodedCommand ();
      remembercells ();
      printAccumulator ();
      printEncodedCommand ();
      printCounters ();
      printEditableCell ();
      printCPUcache ();

      if (rk_readkey (&key) == 0)
        {
          sc_regGet (T, &t_value);
          if (!t_value)
            {
              if (key == KEY_R)
                {
                  sc_regSet (T, 1);
                  stop_timer ();
                }
            }
          else
            {
              switch (key)
                {
                case KEY_ESC:
                  rk_mytermrestore ();
                  mt_setdefaultcolor ();
                  mt_clrscr ();
                  return 0;

                case KEY_UP:
                  moveCursorUp ();
                  mt_clrscr ();
                  break;

                case KEY_DOWN:
                  moveCursorDown ();
                  mt_clrscr ();
                  break;

                case KEY_LEFT:
                  moveCursorLeft ();
                  mt_clrscr ();
                  break;

                case KEY_RIGHT:
                  moveCursorRight ();
                  mt_clrscr ();
                  break;

                case KEY_ENTER:
                  enterEditMode ();
                  break;

                case KEY_F5:
                  editAccumulator ();
                  break;

                case KEY_F6:
                  editInstructionCounter ();
                  break;

                case KEY_L:
                  loadMemoryFromFile ();
                  mt_clrscr ();
                  cache_init ();
                  printMemory ();
                  printFlags ();
                  printCommandList ();
                  printCPUcache ();
                  printDecodedCommand ();
                  remembercells ();
                  printAccumulator ();
                  printEncodedCommand ();
                  printCounters ();
                  printEditableCell ();
                  break;

                case KEY_S:
                  saveMemoryToFile ();
                  break;

                case KEY_I:
                  sc_memoryInit ();
                  sc_accumulatorInit ();
                  sc_icounterInit ();
                  sc_regInit ();
                  sc_remembercellsinit ();
                  cache_init ();
                  sc_tickSet (0);
                  mt_clrscr ();
                  break;

                case KEY_R:
                  sc_regGet (T, &t_value);
                  if (t_value)
                    {
                      sc_regSet (T, 0);
                      signal (SIGALRM, IRC);
                      signal (SIGUSR1, IRC);
                      raise (SIGALRM);
                      rk_mytermregime (0, 0, 0, 0, 1);
                      start_timer ();
                    }
                  else
                    {
                      sc_regSet (T, 1);
                      rk_mytermregime (0, 0, 1, 0, 1);
                      stop_timer ();
                    }
                  break;

                case KEY_T:
                  sc_regGet (T, &t_value);
                  if (t_value)
                    {
                      CU ();
                    }
                  break;

                default:
                  break;
                }
            }
        }
      usleep (50000);
    }

  mt_gotoXY (30, 1);

  return 0;
}
