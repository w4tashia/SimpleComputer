#include "control.h"
#include "myReadkey.h"
#include "mySimpleComputer.h"
#include "myTerm.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#define ACC_ADDR MEM_SIZE
#define IC_ADDR (MEM_SIZE + 1)

void
moveCursorUp (void)
{
  if (currentCellIndex < MEM_COLS)
    currentCellIndex += MEM_COLS * 12;
  else
    currentCellIndex -= MEM_COLS;
}

void
moveCursorDown (void)
{
  if (currentCellIndex >= MEM_COLS * 12)
    currentCellIndex %= MEM_COLS;
  else
    currentCellIndex += MEM_COLS;
}

void
moveCursorLeft (void)
{
  if (currentCellIndex % MEM_COLS == 0)
    currentCellIndex += MEM_COLS - 1;
  else
    --currentCellIndex;
}

void
moveCursorRight (void)
{
  if (currentCellIndex % MEM_COLS == MEM_COLS - 1)
    currentCellIndex -= MEM_COLS - 1;
  else
    ++currentCellIndex;
}

void
sc_editcurrentcell (int address)
{
  char buf[16];
  struct termios oldt, newt;
  int row, col;
  unsigned value;
  bool is_mem = false;

  if (address < MEM_SIZE)
    {
      if (sc_memoryGet (address, (int *)&value) != 0)
        return;
      is_mem = true;
      row = 3 + (address / MEM_COLS);
      col = 2 + (address % MEM_COLS) * 6;
    }
  else if (address == ACC_ADDR)
    {
      int v;
      if (sc_accumulatorGet (&v) != 0)
        return;
      value = (unsigned)v & 0x7FFF;
      row = 2;
      col = 82;
    }
  else if (address == IC_ADDR)
    {
      int v;
      if (sc_icounterGet (&v) != 0)
        return;
      value = (unsigned)v & 0x7FFF;
      row = 5;
      col = 92;
    }
  else
    return;

  tcgetattr (STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag |= ICANON | ECHO;
  tcsetattr (STDIN_FILENO, TCSANOW, &newt);

  mt_gotoXY (30, 1);
  printf ("Ожидание ввода");
  fflush (stdout);

  mt_gotoXY (row, col);
  mt_setbgcolor (WHITE);
  mt_setfgcolor (BLACK);
  printf ("     ");
  mt_gotoXY (row, col);
  fflush (stdout);

  if (fgets (buf, sizeof (buf), stdin))
    {
      size_t len = strlen (buf);
      if (len && buf[len - 1] == '\n')
        buf[--len] = '\0';

      char *p = buf;
      bool negative = false;
      if (*p == '+' || *p == '-')
        {
          negative = (*p == '-');
          p++;
        }

      if (strlen (p) != 4)
        {
          sc_regSet (P, 1);
        }
      else
        {
          char cmdHex[3] = { p[0], p[1], '\0' };
          char opdHex[3] = { p[2], p[3], '\0' };

          if (!isxdigit ((unsigned char)cmdHex[0])
              || !isxdigit ((unsigned char)cmdHex[1])
              || !isxdigit ((unsigned char)opdHex[0])
              || !isxdigit ((unsigned char)opdHex[1]))
            {
              sc_regSet (E, 1);
            }
          else
            {
              unsigned cmd = strtoul (cmdHex, NULL, 16);
              unsigned opd = strtoul (opdHex, NULL, 16);
              if (cmd > 0x7F || opd > 0x7F)
                {
                  sc_regSet (P, 1);
                }
              else
                {
                  unsigned raw = (cmd << 7) | opd;
                  int finalval;
                  if (negative)
                    {
                      finalval = (int)raw - (1 << 14);
                    }
                  else
                    {
                      finalval = (int)raw;
                    }

                  if (is_mem)
                    {
                      sc_memorySet (address, finalval);
                    }
                  else if (address == ACC_ADDR)
                    {
                      sc_accumulatorSet (finalval);
                    }
                  else
                    {
                      sc_icounterSet (finalval);
                      currentCellIndex = finalval;
                    }

                  mt_setbgcolor (BLACK);
                  mt_setfgcolor (WHITE);
                  mt_gotoXY (row, col);
                  if (negative)
                    putchar ('-');
                  printf ("%02X%02X", cmd, opd);
                  fflush (stdout);

                  sc_regSet (P, 0);
                  sc_regSet (E, 0);
                }
            }
        }
    }

  tcsetattr (STDIN_FILENO, TCSANOW, &oldt);
  mt_setdefaultcolor ();
  fflush (stdout);
}

void
enterEditMode (void)
{
  sc_editcurrentcell (currentCellIndex);
}

void
editAccumulator (void)
{
  sc_editcurrentcell (ACC_ADDR);
}

void
editInstructionCounter (void)
{
  sc_editcurrentcell (IC_ADDR);
}

void
loadMemoryFromFile (void)
{
  char filename[128];
  rk_mytermrestore ();
  mt_gotoXY (30, 1);
  printf ("Load file: ");
  fflush (stdout);

  if (scanf ("%127s", filename) == 1)
    {
      sc_memoryLoad (filename);
    }
  rk_mytermregime (0, 0, 1, 0, 1);
  mt_clrscr ();
}

void
saveMemoryToFile (void)
{
  char filename[128];

  rk_mytermrestore ();
  mt_gotoXY (30, 1);
  printf ("Save file: ");
  fflush (stdout);

  if (scanf ("%127s", filename) == 1)
    {
      sc_memorySave (filename);
    }

  rk_mytermregime (0, 0, 1, 0, 1);

  mt_clrscr ();
}
