#include "myCache.h"
#include "mySimpleComputer.h"
#include <stdio.h>

int memory[MEM_SIZE];

int
sc_memoryInit (void)
{
  for (int i = 0; i < MEM_SIZE; i++)
    {
      memory[i] = 0;
    }
  return 0;
}

int
sc_memorySet (int address, int value)
{
  if (address < 0 || address >= MEM_SIZE)
    {
      sc_regSet (M, 1);
      return -1;
    }

  if (value < -16384 || value > 16383)
    {
      sc_regSet (P, 1);
      return -1;
    }

  if (value < 0)
    {
      value = (1 << 15) + value;
    }

  memory[address] = value;

  modArr[modIndex].address = address;

  modArr[modIndex].value = value;

  modIndex = (modIndex + 1) % MOD_BUFFER_SIZE;

  if (modCount < MOD_BUFFER_SIZE)
    {
      modCount++;
    }

  return 0;
}

int
sc_memoryGet (int address, int *value)
{
  if (address < 0 || address >= MEM_SIZE || value == NULL)
    return -1;

  *value = memory[address];

  if (*value > 0x7FFF)
    {
      *value -= (1 << 15);
    }

  return 0;
}

int
sc_memorySave (const char *filename)
{
  if (filename == NULL)
    return -1;

  FILE *fp = fopen (filename, "wb");
  if (fp == NULL)
    return -1;

  size_t count = fwrite (memory, sizeof (int), MEM_SIZE, fp);
  fclose (fp);

  if (count != MEM_SIZE)
    return -1;

  return 0;
}

int
sc_memoryLoad (const char *filename)
{
  if (filename == NULL)
    return -1;

  FILE *fp = fopen (filename, "rb");
  if (fp == NULL)
    return -1;

  int temp[MEM_SIZE];
  size_t count = fread (temp, sizeof (int), MEM_SIZE, fp);
  fclose (fp);

  if (count != MEM_SIZE)
    return -1;

  for (int i = 0; i < MEM_SIZE; i++)
    {
      memory[i] = temp[i];
    }

  return 0;
}

void
sc_remembercellsinit (void)
{
  modCount = 0;
  modIndex = 0;
}

int *
sc_get_line (int row)
{
  if (row < 0 || row * CACHE_LINE_SIZE >= MEM_SIZE)
    {
      return NULL;
    }
  return &memory[row * CACHE_LINE_SIZE];
}
