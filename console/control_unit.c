#include "control_unit.h"
#include "control.h"
#include "myReadkey.h"
#include "mySimpleComputer.h"
#include "myTerm.h"
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>

extern int t_value;

volatile sig_atomic_t run_mode = 0;
volatile sig_atomic_t step_request = 0;
extern int currentCellIndex;

void
start_timer (void)
{
  struct itimerval it = { .it_interval = { .tv_sec = 0, .tv_usec = 250000 },
                          .it_value = { .tv_sec = 0, .tv_usec = 250000 } };
  setitimer (ITIMER_REAL, &it, NULL);
}

void
stop_timer (void)
{
  struct itimerval it = { 0 };
  setitimer (ITIMER_REAL, &it, NULL);
}

void
clearLine (int row)
{
  mt_gotoXY (row, 1);
  printf ("                                                                   "
          "             ");
  mt_gotoXY (row, 1);
  fflush (stdout);
}

void
IRC (int signum)
{
  if (signum == SIGUSR1)
    {
      sc_memoryInit ();
      sc_accumulatorInit ();
      sc_icounterInit ();
      sc_regInit ();
      sc_remembercellsinit ();
      return;
    }
  sc_regGet (T, &t_value);
  if (t_value && !step_request)
    return;

  mt_clrscr ();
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
  fflush (stdout);

  CU ();

  if (step_request)
    {
      step_request = 0;
    }
}

int
ALU (int command, int operand)
{
  int a, b, tmp;
  sc_accumulatorGet (&a);
  sc_memoryGet (operand, &b);
  if (b & 0x4000)
    b |= ~0x7FFF;
  switch (command)
    {
    case 0x14: // LOAD
      return sc_accumulatorSet (b);
    case 0x15: // STORE
      return sc_memorySet (operand, a);
    case 0x1E: // ADD
      tmp = a + b;
      if (tmp < -16384)
        {
          tmp = -16384;
          sc_regSet (P, 1);
        }
      else if (tmp > 16383)
        {
          tmp = 16383;
          sc_regSet (P, 1);
        }
      return sc_accumulatorSet (tmp);
    case 0x1F: // SUB
      tmp = a - b;
      if (tmp < -16384)
        {
          tmp = -16384;
          sc_regSet (P, 1);
        }
      else if (tmp > 16383)
        {
          tmp = 16383;
          sc_regSet (P, 1);
        }
      return sc_accumulatorSet (tmp);
    case 0x20: // DIVIDE
      if (b == 0)
        {
          sc_regSet (O, 1);
          return -1;
        }
      return sc_accumulatorSet (a / b);
    case 0x21: // MUL
      tmp = a * b;
      if (tmp < -16384 || tmp > 16383)
        {
          sc_regSet (O, 1);
          return -1;
        }
      return sc_accumulatorSet (tmp);
    case 0x30:
    case 0x31:
      return 0;
    default:
      sc_regSet (E, 1);
      return -1;
    }
}

void
CU (void)
{
  sc_regSet (P, 0);
  sc_regSet (O, 0);
  sc_regSet (M, 0);

  int ic, raw, cmd, opd, acc;
  sc_icounterGet (&ic);
  sc_memoryGet (ic, &raw);
  sc_commandDecode (raw, &cmd, &opd);

  sc_regGet (T, &t_value);

  bool jumped = false;
  bool was_running = t_value;

  switch (cmd)
    {
    case 0x00: // NOP
      mt_clrscr ();
      break;

    case 0x01: // CPUINFO
      clearLine (30);
      clearLine (31);
      mt_gotoXY (30, 1);
      printf ("Рубцов Р. К. ИА331");
      mt_gotoXY (31, 1);
      printf ("Любимов К. А. ИА331");
      fflush (stdout);
      break;

    case 0x0A: // READ
      if (was_running)
        {
          sc_regSet (T, 1);
          stop_timer ();
        }
      sc_editcurrentcell (opd);
      clearLine (30);
      fflush (stdout);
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
      if (was_running)
        {
          sc_regSet (T, 0);
          start_timer ();
        }
      break;

    case 0x0B: // WRITE
      clearLine (30);
      sc_memoryGet (opd, &acc);
      acc &= 0x7FFF;
      mt_gotoXY (30, 1);
      printf ("Value at [%02X] = %d", opd, fromTwosComplement15 (acc));
      fflush (stdout);
      break;

    case 0x28: // JUMP
      sc_icounterSet (opd);
      currentCellIndex = opd;
      jumped = true;
      break;
    case 0x29: // JNEG
      sc_accumulatorGet (&acc);
      if (acc < 0)
        {
          sc_icounterSet (opd);
          currentCellIndex = opd;
          jumped = true;
        }
      break;
    case 0x2A: // JZ
      sc_accumulatorGet (&acc);
      if (acc == 0)
        {
          sc_icounterSet (opd);
          currentCellIndex = opd;
          jumped = true;
        }
      break;
    case 0x2B: // HALT
      sc_regGet (T, &t_value);
      if (!t_value)
        {
          stop_timer ();
          sc_regSet (T, 1);
        }
      jumped = true;
      break;
    default:
      if (cmd < 0x50)
        ALU (cmd, opd);
      else
        sc_regSet (E, 1);
    }

  if (!jumped)
    {
      int next = (ic + 1) % MEM_SIZE;
      sc_icounterSet (next);
      currentCellIndex = next;
    }
}
