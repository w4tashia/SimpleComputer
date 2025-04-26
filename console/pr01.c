<<<<<<< Updated upstream
#include "../myReadkey/myReadkey.h"
=======
>>>>>>> Stashed changes
#include "control.h"
#include "control_unit.h"
#include "myReadkey.h"
#include "mySimpleComputer.h"
#include "myTerm.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

Modification modArr[MOD_BUFFER_SIZE];
int modCount = 0;
int modIndex = 0;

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

<<<<<<< Updated upstream
=======
  sc_memorySet (0, -1);
  sc_memorySet (1, 1488);
  sc_memorySet (2, 16383);
  sc_memorySet (3, -1488);
  sc_memorySet (4, 666);
  sc_memorySet (5, 777);
  sc_memorySet (6, 111);
  sc_memorySet (7, -666);
  sc_memorySet (8, 1);

>>>>>>> Stashed changes
  while (1)
    {
      mt_gotoXY (1, 1);

      rk_mytermregime (0, 0, 1, 0, 1);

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

      if (rk_readkey (&key) == 0)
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
              break;

            case KEY_DOWN:
              moveCursorDown ();
              break;

            case KEY_LEFT:
              moveCursorLeft ();
              break;

            case KEY_RIGHT:
              moveCursorRight ();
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
              break;

            case KEY_S:
              saveMemoryToFile ();
              break;

            case KEY_I:
              sc_memoryInit ();
              sc_accumulatorInit ();
              sc_icounterInit ();
              sc_regInit ();
<<<<<<< Updated upstream
              sc_remembercellsinit();
=======
              sc_remembercellsinit ();
              mt_clrscr ();
              break;

            case KEY_R:
              if (!run_mode)
                {
                  run_mode = 1;
                  signal (SIGALRM, IRC);
                  signal (SIGUSR1, IRC);
                  CU ();
                  start_timer ();
                }
              else
                {
                  run_mode = 0;
                }
              break;

            case KEY_T:
              if (!run_mode)
                {
                  CU ();
                }
>>>>>>> Stashed changes
              break;

            default:
              break;
            }
        }
      usleep (1);
    }

  return 0;
}
