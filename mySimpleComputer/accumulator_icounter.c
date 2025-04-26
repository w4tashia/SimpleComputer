#include "mySimpleComputer.h"
#include <signal.h>

extern Modification modArr[];
extern int modCount;

int accumulator = 0;
int accumulator_initialized = 0;
int icounter = 0;

int
sc_accumulatorInit (void)
{
  accumulator = 0;
  accumulator_initialized = 1;
  return 0;
}

int
sc_accumulatorSet (int value)
{
  if (value < -16384 || value > 16383)
    return -1;
  accumulator = value;
  accumulator_initialized = 1;
  return 0;
}

int
sc_accumulatorGet (int *value)
{
  if (value == NULL || !accumulator_initialized)
    return -1;
  *value = accumulator;
  return 0;
}

int
sc_icounterInit (void)
{
  icounter = 0;
  return 0;
}

int
sc_icounterGet (int *value)
{
  if (value == NULL)
    return -1;
  *value = icounter;
  return 0;
}

int
sc_icounterSet (int value)
{
  if (value < 0 || value >= MEM_SIZE)
    return -1;

  icounter = value;
  return 0;
}

int
sc_tickGet (int *value)
{
  if (value == NULL)
    return -1;
  *value = tick_counter;
  return 0;
}

int
sc_tickSet (int value)
{
  if (value < 0 || value > 99)
    return -1;
  tick_counter = value;
  return 0;
}
