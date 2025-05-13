#include "control.h"
#include "myBigChars.h"
#include "myCache.h"
#include "myReadkey.h"
#include "mySimpleComputer.h"
#include "myTerm.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

extern int currentCellIndex;
int currentCellIndex = 0;
int tick_counter = 0;

int
mt_getch (void)
{
  int ch;
  struct termios oldt, newt;
  tcgetattr (STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr (STDIN_FILENO, TCSANOW, &newt);
  ch = getchar ();
  tcsetattr (STDIN_FILENO, TCSANOW, &oldt);
  return ch;
}

void
printCell (int address, enum colors fg, enum colors bg)
{
  int rowOffset = 2 + (address / MEM_COLS);
  int colOffset = 2 + (address % MEM_COLS) * 6;
  mt_gotoXY (rowOffset, colOffset);
  mt_setfgcolor (fg);
  mt_setbgcolor (bg);

  int value;
  if (cache_peek (address, &value) == 0)
    {
      int sign, command, operand;
      if (sc_commandDecode (value, &sign, &command, &operand) == -1)
        {
          mt_setfgcolor (RED);
          mt_setdefaultcolor ();
          return;
        }
      printf ("%c%02X%02X", sign ? '-' : '+', command, operand);
    }
  else
    {
      mt_setbgcolor (BLACK);
      printf ("     ");
    }
  mt_setdefaultcolor ();
}

void
printCells (void)
{
  for (int i = 0; i < MEM_COLS; i++)
    {
      for (int j = 0; j < MEM_ROWS; j++)
        {
          int address = i * MEM_ROWS + j;
          if (address == currentCellIndex)
            {
              printCell (address, YELLOW, BLACK);
            }
          else
            {
              printCell (address, DEFAULT, BLACK);
            }
        }
    }
}

void
printMemory (void)
{
  int startX = 1, startY = 1;
  int width = 62, height = 15;
  bc_box (startX, startY, height, width, MAGENTA, BLACK, "Оперативная память",
          WHITE, BLACK);
  printCells ();
}

void
printCounters (void)
{
  int startX = 4, startY = 63;
  int width = 24, height = 3;
  bc_box (startX, startY, height, width, MAGENTA, BLACK, "Счетчик Команд",
          WHITE, BLACK);
  mt_setfgcolor (YELLOW);
  mt_setbgcolor (BLACK);

  int ic, ticks;
  if (sc_icounterSet (currentCellIndex) == 0 && sc_tickGet (&ticks) == 0)
    {
      sc_icounterGet (&ic);
      mt_gotoXY (startX + 1, startY + 4);
      printf ("T: %02d   IC: +%04X", ticks, ic);
    }
  else
    {
      mt_gotoXY (startX + 1, startY + 7);
      mt_setfgcolor (RED);
      printf ("Ошибка IC");
    }
  mt_setdefaultcolor ();
}

int
fromTwosComplement15 (int raw)
{
  raw &= 0x7FFF;
  if (raw & (1 << 14))
    {
      return raw - (1 << 15);
    }
  return raw;
}

void
printDecodedCommand (void)
{
  int startX = 16, startY = 1;
  int width = 62, height = 3;
  bc_box (startX, startY, height, width, MAGENTA, BLACK,
          "Редактируемая ячейка (формат)", WHITE, BLACK);
  mt_setfgcolor (YELLOW);
  mt_setbgcolor (BLACK);

  int raw;
  if (cache_peek (currentCellIndex, &raw) == -1)
    {
      mt_gotoXY (startX + 1, startY + 21);
      mt_setfgcolor (RED);
      printf ("Ошибка чтения ячейки");
      mt_setdefaultcolor ();
      return;
    }
  raw &= 0x7FFF;
  int signed_val = fromTwosComplement15 (raw);
  mt_gotoXY (startX + 1, startY + 1);
  printf (" dec: %+06d | hex: %04X | oct: %05o | bin: ", signed_val, raw, raw);
  for (int i = 14; i >= 0; i--)
    {
      printf ("%d", (raw >> i) & 1);
    }
  mt_setdefaultcolor ();
}

void
printEncodedCommand (void)
{
  int startX = 4, startY = 87;
  int width = 24, height = 3;
  bc_box (startX, startY, height, width, MAGENTA, BLACK, "Команда", WHITE,
          BLACK);

  int value;
  if (cache_peek (currentCellIndex, &value) == -1)
    {
      mt_gotoXY (startX + 1, startY + 4);
      mt_setfgcolor (RED);
      mt_setbgcolor (BLACK);
      printf (" Ошибка чтения");
      mt_setdefaultcolor ();
      return;
    }
  int sign, command, operand;
  mt_gotoXY (startX + 1, startY + 4);
  if (sc_commandDecode (value, &sign, &command, &operand) == -2)
    {
      mt_setbgcolor (BLACK);
      mt_setfgcolor (RED);
      printf ("!");
    }
  mt_setfgcolor (YELLOW);
  mt_setbgcolor (BLACK);
  printf ("  %c  %02X : %02X    ", sign ? '-' : '+', command, operand);
  mt_setdefaultcolor ();
}

void
printEditableCell (void)
{
  int boxX = 8;
  int boxY = 65;
  int boxWidth = 48;
  int boxHeight = 12;

  bc_box (boxX - 1, boxY - 2, boxHeight, boxWidth, MAGENTA, BLACK,
          "Редактируемая ячейка (увеличенно)", WHITE, BLACK);

  int value;
  int is_valid_index = (currentCellIndex >= 0 && currentCellIndex < MEM_SIZE);

  if (!is_valid_index)
    {
      int offset = 0;
      bc_printbigchar (bigchars[18], boxX, boxY + offset, RED, BLACK);
      offset += 9;
      bc_printbigchar (bigchars[16], boxX, boxY + offset, RED, BLACK);
      offset += 9;
      bc_printbigchar (bigchars[18], boxX, boxY + offset, RED, BLACK);
      offset += 9;
      bc_printbigchar (bigchars[16], boxX, boxY + offset, RED, BLACK);
      offset += 9;
      bc_printbigchar (bigchars[18], boxX, boxY + offset, RED, BLACK);

      mt_gotoXY (boxX + 9, boxY + 0);
      mt_setfgcolor (RED);
      mt_setbgcolor (BLACK);
      printf ("Недопустимый адрес");
      printf ("\n");

      return;
    }

  cache_peek (currentCellIndex, &value);

  int ss;
  int is_negative = value & 0x4000;
  char sign = is_negative ? '-' : '+';

  int command = 0, operand = 0;
  if (sc_commandDecode (value & 0x3FFF, &ss, &command, &operand) == -1)
    {
      sc_regSet (E, 1);
      command = 0;
      operand = 0;
    }

  int sign_index;
  switch (sign)
    {
    case '+':
      sign_index = 16;
      break;
    case '-':
      sign_index = 18;
      break;
    default:
      sign_index = 17;
      break;
    }

  int cmd_high = (command >> 4) & 0xF;
  int cmd_low = command & 0xF;
  int op_high = (operand >> 4) & 0xF;
  int op_low = operand & 0xF;

  int offset = 0;
  bc_printbigchar (bigchars[sign_index], boxX, boxY + offset, WHITE, BLACK);
  offset += 9;
  bc_printbigchar (bigchars[cmd_high], boxX, boxY + offset, WHITE, BLACK);
  offset += 9;
  bc_printbigchar (bigchars[cmd_low], boxX, boxY + offset, WHITE, BLACK);
  offset += 9;
  bc_printbigchar (bigchars[op_high], boxX, boxY + offset, WHITE, BLACK);
  offset += 9;
  bc_printbigchar (bigchars[op_low], boxX, boxY + offset, WHITE, BLACK);

  mt_gotoXY (boxX + 9, boxY + 0);
  mt_setfgcolor (GREEN);
  mt_setbgcolor (BLACK);
  printf ("Текущая ячейка: +%04X", currentCellIndex);
  printf ("\n");
}

void
printFlags (void)
{
  int startX = 1, startY = 87;
  int width = 24, height = 3;
  bc_box (startX, startY, height, width, MAGENTA, BLACK, "Флаги", WHITE,
          BLACK);
  mt_gotoXY (startX + 1, startY + 4);
  mt_setfgcolor (YELLOW);
  mt_setbgcolor (BLACK);
  int flagP, flagO, flagM, flagT, flagE;
  sc_regGet (P, &flagP);
  sc_regGet (O, &flagO);
  sc_regGet (M, &flagM);
  sc_regGet (T, &flagT);
  sc_regGet (E, &flagE);
  printf (" %c  %c  %c  %c  %c", flagP ? 'P' : '_', flagO ? '0' : '_',
          flagM ? 'M' : '_', flagT ? 'T' : '_', flagE ? 'E' : '_');
  mt_setdefaultcolor ();
}

void
printAccumulator (void)
{
  int startX = 1, startY = 63;
  int width = 24, height = 3;
  bc_box (startX, startY, height, width, MAGENTA, BLACK, "Аккумулятор", WHITE,
          BLACK);
  mt_setfgcolor (YELLOW);
  mt_setbgcolor (BLACK);
  mt_gotoXY (startX + 1, startY + 2);

  int accum;
  if (sc_accumulatorGet (&accum) == -1)
    {
      mt_setfgcolor (RED);
      printf ("Ошибка чтения");
    }
  else
    {
      char sign = (accum & 0x4000) ? '-' : '+';
      int raw16 = accum & 0x3FFF;
      int raw15 = accum & 0x7FFF;
      int command = (raw16 >> 7) & 0x7F;
      int operand = raw16 & 0x7F;
      printf ("sc: %c%02X%02X  hex: %04X", sign, command, operand, raw15);
    }
  mt_setdefaultcolor ();
}

void
remembercells (void)
{
  int startX = 19, startY = 75;
  int width = 12, height = 7;
  bc_box (startX, startY, height, width, MAGENTA, BLACK, "IN--OUT", WHITE,
          BLACK);
  mt_gotoXY (startX, startY + 1);
  mt_setfgcolor (YELLOW);
  mt_setbgcolor (BLACK);

  int oldest = (modCount == MOD_BUFFER_SIZE) ? modIndex : 0;
  for (int i = 0; i < modCount; i++)
    {
      int idx = (oldest + i) % MOD_BUFFER_SIZE;
      int addr = modArr[idx].address;
      int value = modArr[idx].value;
      char sign = (value & 0x4000) ? '-' : '+';
      int raw = value & 0x3FFF;
      int command = (raw >> 7) & 0x7F;
      int operand = raw & 0x7F;
      mt_gotoXY (startX + 1 + i, startY + 1);
      printf ("%02d> %c%02X%02X", addr, sign, command, operand);
    }
  mt_setdefaultcolor ();
}

void
printCommandList (void)
{
  int startX = 19, startY = 87;
  int width = 24, height = 7;
  bc_box (startX, startY, height, width, MAGENTA, BLACK, "Клавишы", WHITE,
          BLACK);
  mt_setfgcolor (YELLOW);
  mt_setbgcolor (BLACK);
  mt_gotoXY (startX + 1, startY + 2);
  printf ("l-Load s-Save i-Reset");
  mt_gotoXY (startX + 2, startY + 2);
  printf ("r-Run  t-Step");
  mt_gotoXY (startX + 3, startY + 2);
  printf ("ESC-Выход");
  mt_gotoXY (startX + 4, startY + 2);
  printf ("F5-Accumulator");
  mt_gotoXY (startX + 5, startY + 2);
  printf ("F6-Inst. counter");
  mt_setdefaultcolor ();
}

void
checkOutputIsTerminal (void)
{
  if (!isatty (fileno (stdout)))
    {
      fprintf (stderr, "Ошибка: вывод должен быть направлен в терминал.\n");
      exit (1);
    }
}

void
checkTerminalSize (void)
{
  int rows, cols;
  if (mt_getscreensize (&rows, &cols) == -1)
    {
      fprintf (stderr, "Ошибка: не удалось получить размер экрана.\n");
      exit (1);
    }
  const int minRows = 25, minCols = 80;
  if (rows < minRows || cols < minCols)
    {
      fprintf (stderr,
               "Ошибка: размер экрана слишком мал. Требуется минимум %dx%d.\n",
               minRows, minCols);
      exit (1);
    }
}
