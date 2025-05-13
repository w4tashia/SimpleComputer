#include "myCache.h"
#include "myBigChars.h"
#include "mySimpleComputer.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CACHE_ROWS 5
#define CACHE_LINE_SIZE 10

static int *cache[CACHE_ROWS];
static int cache_line_indices[CACHE_ROWS];
static int dirty[CACHE_ROWS];
static int last_used[CACHE_ROWS];
static int access_counter = 0;

extern int tick_counter;
extern int sc_tickGet (int *value);
extern int sc_tickSet (int value);

static int
find_slot_for_replacement ()
{
  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      if (cache_line_indices[i] < 0)
        return i;
    }
  int lru = 0;
  for (int i = 1; i < CACHE_ROWS; ++i)
    {
      if (last_used[i] < last_used[lru])
        lru = i;
    }
  return lru;
}

static void
log_modification (int address, int value)
{
  modArr[modIndex].address = address;
  modArr[modIndex].value = value;
  modIndex = (modIndex + 1) % MOD_BUFFER_SIZE;
  if (modCount < MOD_BUFFER_SIZE)
    modCount++;
}

void
cache_init ()
{
  srand (time (NULL));
  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      cache[i] = calloc (CACHE_LINE_SIZE, sizeof (int));
      cache_line_indices[i] = -1;
      dirty[i] = 0;
      last_used[i] = 0;
    }
  access_counter = 0;
}

int
value_in_cache (int address)
{
  int row = address / CACHE_LINE_SIZE;
  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      if (cache_line_indices[i] == row)
        return 1;
    }
  return 0;
}

int
cache_read (int address, int *value)
{
  int ticks;
  if (sc_tickGet (&ticks) < 0)
    return -1;
  if (address < 0 || address >= MEM_SIZE)
    return -1;

  int row = address / CACHE_LINE_SIZE;
  int offset = address % CACHE_LINE_SIZE;

  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      if (cache_line_indices[i] == row)
        {
          *value = cache[i][offset];
          sc_tickSet (ticks + 1);
          last_used[i] = ++access_counter;
          return 0;
        }
    }

  sc_tickSet (ticks + 10);
  int rep = find_slot_for_replacement ();

  if (dirty[rep])
    {
      int old_row = cache_line_indices[rep];
      for (int j = 0; j < CACHE_LINE_SIZE; ++j)
        {
          sc_memorySet (old_row * CACHE_LINE_SIZE + j, cache[rep][j]);
        }
      dirty[rep] = 0;
    }

  cache_line_indices[rep] = row;
  for (int j = 0; j < CACHE_LINE_SIZE; ++j)
    {
      sc_memoryGet (row * CACHE_LINE_SIZE + j, &cache[rep][j]);
    }
  last_used[rep] = ++access_counter;
  *value = cache[rep][offset];

  return 0;
}

int
cache_write (int address, int value)
{
  int ticks;
  if (sc_tickGet (&ticks) < 0)
    return -1;
  if (address < 0 || address >= MEM_SIZE)
    return -1;

  int row = address / CACHE_LINE_SIZE;
  int offset = address % CACHE_LINE_SIZE;

  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      if (cache_line_indices[i] == row)
        {
          cache[i][offset] = value;
          dirty[i] = 1;
          last_used[i] = ++access_counter;
          sc_tickSet (ticks + 1);
          log_modification (address, value);
          return 0;
        }
    }

  sc_tickSet (ticks + 10);

  int rep = find_slot_for_replacement ();

  if (dirty[rep])
    {
      int old_row = cache_line_indices[rep];
      for (int j = 0; j < CACHE_LINE_SIZE; ++j)
        {
          sc_memorySet (old_row * CACHE_LINE_SIZE + j, cache[rep][j]);
        }
      dirty[rep] = 0;
    }

  cache_line_indices[rep] = row;
  for (int j = 0; j < CACHE_LINE_SIZE; ++j)
    {
      sc_memoryGet (row * CACHE_LINE_SIZE + j, &cache[rep][j]);
    }

  cache[rep][offset] = value;
  dirty[rep] = 1;
  last_used[rep] = ++access_counter;
  log_modification (address, value);

  return 0;
}

void
cache_update ()
{
  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      if (cache_line_indices[i] >= 0 && dirty[i])
        {
          int row_addr = cache_line_indices[i] * CACHE_LINE_SIZE;
          for (int j = 0; j < CACHE_LINE_SIZE; ++j)
            {
              sc_memorySet (row_addr + j, cache[i][j]);
            }
          dirty[i] = 0;
        }
    }
}

void
printCPUcache (void)
{
  int sign, command, operand;
  int x = 19, y = 1, w = 74, h = CACHE_ROWS + 2;

  bc_box (x, y, h, w, MAGENTA, BLACK, "Кэш процессора", WHITE, BLACK);
  mt_setfgcolor (WHITE);

  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      int row = cache_line_indices[i];
      int base_addr = (row >= 0) ? row * CACHE_LINE_SIZE : 0;

      for (int j = 0; j <= CACHE_LINE_SIZE; ++j)
        {
          mt_gotoXY (x + 1 + i, y + 4 + j * 6);
          if (j == 0)
            {
              printf ("%04X:", base_addr);
            }
          else if (row < 0 || cache[i] == NULL)
            {
              printf ("     ");
            }
          else
            {
              int val = cache[i][j - 1];
              if (sc_commandDecode (val, &sign, &command, &operand) < 0)
                {
                  printf (" ?????");
                }
              else
                {
                  printf (" %c%02X%02X", sign ? '-' : '+', command, operand);
                }
            }
        }
    }

  printf ("\n\n\n");

  mt_setdefaultcolor ();
}

int
cache_peek (int address, int *value)
{
  if (address < 0 || address >= MEM_SIZE)
    return -1;

  int row = address / CACHE_LINE_SIZE;
  int offset = address % CACHE_LINE_SIZE;

  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      if (cache_line_indices[i] == row)
        {
          *value = cache[i][offset];
          return 0;
        }
    }

  int rep = find_slot_for_replacement ();
  if (dirty[rep])
    {
      int old_row = cache_line_indices[rep];
      for (int j = 0; j < CACHE_LINE_SIZE; ++j)
        sc_memorySet (old_row * CACHE_LINE_SIZE + j, cache[rep][j]);
      dirty[rep] = 0;
    }
  cache_line_indices[rep] = row;
  for (int j = 0; j < CACHE_LINE_SIZE; ++j)
    sc_memoryGet (row * CACHE_LINE_SIZE + j, &cache[rep][j]);
  *value = cache[rep][offset];
  return 0;
}

int
cache_poke (int address, int value)
{
  if (address < 0 || address >= MEM_SIZE)
    return -1;
  if (sc_memorySet (address, value) != 0)
    return -1;
  int row = address / CACHE_LINE_SIZE;
  int offset = address % CACHE_LINE_SIZE;
  for (int i = 0; i < CACHE_ROWS; ++i)
    {
      if (cache_line_indices[i] == row)
        {
          cache[i][offset] = value;
          break;
        }
    }
  return 0;
}
