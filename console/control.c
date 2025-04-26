#include "control.h"
#include "../myReadkey/myReadkey.h"
#include "mySimpleComputer.h"
#include "myTerm.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
<<<<<<< Updated upstream
=======
#include <string.h>
#include <termios.h>
#include <unistd.h>

#define ACC_ADDR MEM_SIZE
#define IC_ADDR (MEM_SIZE + 1)
    >>>>>>> Stashed changes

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

static void
<<<<<<< Updated upstream
drawBuffer (int row, int col, char *buffer, int pos)
{
  mt_gotoXY (row, col);
  for (int i = 0; i < 6; i++)
    {
      if (i == pos)
        {
          mt_setbgcolor (WHITE);
          mt_setfgcolor (BLACK);
        }
      putchar (buffer[i]);
      mt_setbgcolor (BLACK);
      mt_setfgcolor (YELLOW);
    }
  fflush (stdout);
}

static void
inplaceEdit (int row, int col, int *value_ptr, int min_val, int max_val,
             int width, bool hasSign, bool writeToMemory)
{
  int orig = *value_ptr;
  char buffer[8] = { 0 };

  if (hasSign)
    snprintf (buffer, sizeof (buffer), "%+0*d", width, orig);
  else
    snprintf (buffer, sizeof (buffer), "%0*d", width, orig);

  int pos = 0;
  bool editing = true;
  enum keys key;

  drawBuffer (row, col, buffer, pos);

  while (editing)
    {
      rk_readkey (&key);
      switch (key)
        {
        case KEY_LEFT:
          pos = (pos + width - 1) % width;
          break;
        case KEY_RIGHT:
          pos = (pos + 1) % width;
          break;
        case KEY_UP:
        case KEY_DOWN:
          {
            int dir = (key == KEY_UP ? +1 : -1);
            if (hasSign && pos == 0)
              {
                buffer[0] = (buffer[0] == '+' ? '-' : '+');
              }
            else
              {
                char c = buffer[pos];
                if (c >= '0' && c <= '9')
                  {
                    int digit = c - '0';
                    digit = (digit + dir + 10) % 10;
                    buffer[pos] = '0' + digit;
                  }
              }
            break;
          }

        case KEY_ENTER:
          {
            int newval;
            sscanf (buffer, "%d", &newval);

            if (newval >= min_val && newval <= max_val)
              {
                *value_ptr = newval;
                if (writeToMemory)
                  {
                    sc_memorySet (currentCellIndex, *value_ptr);
                  }
              }
            else
              {
                // sc_regSet (P, 1);
              }

            editing = false;
            break;
          }

        case KEY_ESC:
          editing = false;
          break;

        default:
          break;
        }

      drawBuffer (row, col, buffer, pos);
    }

  mt_setbgcolor (BLACK);
  mt_setfgcolor (WHITE);
=======
sc_editcurrentcell (int address)
{
  char buf[16];
  struct termios oldt, newt;
  int row, col;
  unsigned value;
  bool is_mem = false;

  // Получаем текущее значение и координаты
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
>>>>>>> Stashed changes
}

void
enterEditMode (void)
{
<<<<<<< Updated upstream
  int tmp;
  if (sc_memoryGet (currentCellIndex, &tmp) != 0)
    return;
  int row = 3 + (currentCellIndex / MEM_COLS);
  int col = 2 + (currentCellIndex % MEM_COLS) * 6;
  inplaceEdit (row, col, &tmp, -16384, 16383, 6, true, true);
=======
  sc_editcurrentcell (currentCellIndex);
>>>>>>> Stashed changes
}

void
editAccumulator (void)
{
<<<<<<< Updated upstream
  int acc;
  if (sc_accumulatorGet (&acc) != 0)
    return;
  inplaceEdit (2, 82, &acc, -16384, 16383, 6, true, false);

  sc_accumulatorSet (acc);
=======
  sc_editcurrentcell (ACC_ADDR);
>>>>>>> Stashed changes
}

void
editInstructionCounter (void)
{
<<<<<<< Updated upstream
  int ic;
  if (sc_icounterGet (&ic) != 0)
    return;
  inplaceEdit (5, 92, &ic, 0, 127, 5, true, false);

  currentCellIndex = ic;
  sc_icounterSet (ic);
=======
  sc_editcurrentcell (IC_ADDR);
>>>>>>> Stashed changes
}

void
loadMemoryFromFile (void)
{
  char filename[128];
<<<<<<< Updated upstream

  rk_mytermrestore ();

  mt_gotoXY (30, 1);
  printf ("Load file: ");
  fflush (stdout);

=======
  rk_mytermrestore ();
  mt_gotoXY (30, 1);
  printf ("Load file: ");
  fflush (stdout);
>>>>>>> Stashed changes
  if (scanf ("%127s", filename) == 1)
    {
      sc_memoryLoad (filename);
    }
<<<<<<< Updated upstream

  rk_mytermregime (0, 0, 1, 0, 1);

=======
  rk_mytermregime (0, 0, 1, 0, 1);
>>>>>>> Stashed changes
  mt_clrscr ();
}

void
saveMemoryToFile (void)
{
  char filename[128];
<<<<<<< Updated upstream

  rk_mytermrestore ();

  mt_gotoXY (30, 1);
  printf ("Save file: ");
  fflush (stdout);

=======
  rk_mytermrestore ();
  mt_gotoXY (30, 1);
  printf ("Save file: ");
  fflush (stdout);
>>>>>>> Stashed changes
  if (scanf ("%127s", filename) == 1)
    {
      sc_memorySave (filename);
    }
<<<<<<< Updated upstream

  rk_mytermregime (0, 0, 1, 0, 1);

=======
  rk_mytermregime (0, 0, 1, 0, 1);
>>>>>>> Stashed changes
  mt_clrscr ();
}
