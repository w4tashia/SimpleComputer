#include "control.h"
#include "myCache.h"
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

int
sc_editcurrentcell (int address, int *out_value)
{
  char buf[16];
  struct termios oldt, newt;
  int row, col;
  unsigned value;
  bool is_mem = false;
  int result = -1;
  const int MIN_VAL = -(1 << 14);
  const int MAX_VAL = (1 << 14) - 1;

  if (address >= 0 && address < MEM_SIZE)
    {
      if (sc_memoryGet (address, (int *)&value) != 0)
        return -1;
      is_mem = true;
      row = 2 + (address / MEM_COLS);
      col = 2 + (address % MEM_COLS) * 6;
    }
  else if (address == ACC_ADDR)
    {
      int v;
      if (sc_accumulatorGet (&v) != 0)
        return -1;
      value = (unsigned)v & 0x7FFF;
      row = 2;
      col = 69;
    }
  else if (address == IC_ADDR)
    {
      int v;
      if (sc_icounterGet (&v) != 0)
        return -1;
      value = (unsigned)v & 0x7FFF;
      row = 5;
      col = 79;
    }
  else
    {
      return -1;
    }

  tcgetattr (STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag |= (ICANON | ECHO);
  tcsetattr (STDIN_FILENO, TCSANOW, &newt);
  tcflush (STDIN_FILENO, TCIFLUSH);

  mt_gotoXY (27, 1);
  printf ("Введите значение: ");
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
      if (len > 0)
        {
          char *p = buf;
          bool negative = false;
          if (*p == '+' || *p == '-')
            {
              negative = (*p == '-');
              p++;
            }
          if (strlen (p) == 4)
            {
              char cmdHex[3] = { p[0], p[1], '\0' };
              char opdHex[3] = { p[2], p[3], '\0' };
              if (isxdigit (cmdHex[0]) && isxdigit (cmdHex[1])
                  && isxdigit (opdHex[0]) && isxdigit (opdHex[1]))
                {
                  unsigned cmd = strtoul (cmdHex, NULL, 16) & 0x7F;
                  unsigned opd = strtoul (opdHex, NULL, 16) & 0x7F;
                  unsigned raw = (cmd << 7) | opd;
                  int finalval = negative ? (int)raw - (1 << 14) : (int)raw;
                  if (finalval >= MIN_VAL && finalval <= MAX_VAL)
                    {
                      if (is_mem)
                        {
                          *out_value = finalval;
                        }
                      else if (address == ACC_ADDR)
                        {
                          sc_accumulatorSet (finalval);
                        }
                      else
                        {
                          sc_icounterSet (finalval);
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
                      result = 0;
                    }
                  else
                    {
                      sc_regSet (E, 1);
                    }
                }
              else
                {
                  sc_regSet (E, 1);
                }
            }
        }
    }

  tcsetattr (STDIN_FILENO, TCSANOW, &oldt);
  mt_setdefaultcolor ();
  mt_clrscr ();
  fflush (stdout);

  return result;
}

void
enterEditMode (void)
{
  int trash;
  sc_editcurrentcell (currentCellIndex, &trash);
  cache_poke (currentCellIndex, trash);
}

void
editAccumulator (void)
{
  int trash;
  sc_editcurrentcell (ACC_ADDR, &trash);
}

void
editInstructionCounter (void)
{
  int trash;
  sc_editcurrentcell (IC_ADDR, &trash);
}

void
loadMemoryFromFile (void)
{
  char filename[128];
  rk_mytermrestore ();
  mt_gotoXY (27, 1);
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
  mt_gotoXY (27, 1);
  printf ("Save file: ");
  fflush (stdout);

  if (scanf ("%127s", filename) == 1)
    {
      sc_memorySave (filename);
    }

  rk_mytermregime (0, 0, 1, 0, 1);

  mt_clrscr ();
}
