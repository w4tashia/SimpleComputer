#include "mySimpleComputer.h"


int accumulator = 0;
int icounter = 0;


int
sc_accumulatorInit (void)
{
  accumulator = 0;
  return 0;
}


int
sc_accumulatorSet (int value)
{
  if (value < -0x7FFF || value > 0x7FFF)
    return -1;
  accumulator = value;
  return 0;
}


int
sc_accumulatorGet (int *value)
{
  if (value == NULL)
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
sc_icounterSet (int value)
{
  if (value < 0 || value >= MEM_SIZE)
    return -1;
  icounter = value;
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
