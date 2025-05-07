#ifndef MYCACHE_H
#define MYCACHE_H

#include "mySimpleComputer.h"

#define CACHE_ROWS       5
#define CACHE_LINE_SIZE 10

extern int cache_cycles;

void    cache_init(void);
int     value_in_cache(int address);
int     cache_read(int address, int *value);
int     cache_write(int address, int value);
void    printCPUcache(void);
void    cache_update(void);
int cache_peek(int address, int *value);
int cache_poke(int address, int value);

#endif
