#include "myBigChars.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

int
bc_strlen (const char *str)
{
  if (!str)
    return 0;
  int count = 0;
  for (int i = 0; str[i];)
    {
      unsigned char c = str[i];
      int len = 0;
      if ((c & 0x80) == 0x00)
        len = 1;
      else if ((c & 0xE0) == 0xC0)
        len = 2;
      else if ((c & 0xF0) == 0xE0)
        len = 3;
      else if ((c & 0xF8) == 0xF0)
        len = 4;
      else
        return 0;
      for (int j = 1; j < len; ++j)
        if ((str[i + j] & 0xC0) != 0x80)
          return 0;
      i += len;
      count++;
    }
  return count;
}

int
bc_printA (const char *str)
{
  if (!str)
    return -1;
  printf ("\033(0");
  printf ("%s", str);
  printf ("\033(B");
  return 0;
}

int
bc_box (int x1, int y1, int x2, int y2, enum colors box_fg, enum colors box_bg,
        const char *header, enum colors header_fg, enum colors header_bg)
{
  if (x2 < 2 || y2 < 2)
    return -1;

  printf ("\033[%d;%dm", 30 + box_fg, 40 + box_bg);
  printf ("\033(0");

  for (int i = 0; i < x2; ++i)
    {
      for (int j = 0; j < y2; ++j)
        {
          printf ("\033[%d;%dH", x1 + i, y1 + j);
          if (i == 0 && j == 0)
            printf ("l");
          else if (i == 0 && j == y2 - 1)
            printf ("k");
          else if (i == x2 - 1 && j == 0)
            printf ("m");
          else if (i == x2 - 1 && j == y2 - 1)
            printf ("j");
          else if (i == 0 || i == x2 - 1)
            printf ("q");
          else if (j == 0 || j == y2 - 1)
            printf ("x");
          else
            printf (" ");
        }
    }

  printf ("\033(B");

  if (header && bc_strlen (header))
    {
      int len = bc_strlen (header);
      int pos = y1 + (y2 - len) / 2;
      printf ("\033[%d;%dH", x1, pos);
      printf ("\033[%d;%dm", 30 + header_fg, 40 + header_bg);
      printf ("%s", header);
    }

  printf ("\033[0m");
  return 0;
}

int
bc_setbigcharpos (int *big, int x, int y, int value)
{
  if (!big || x < 0 || x > 7 || y < 0 || y > 7)
    return -1;
  int bit = x * 8 + y;
  int index = bit / 32;
  int shift = bit % 32;
  if (value)
    big[index] |= (1 << shift);
  else
    big[index] &= ~(1 << shift);
  return 0;
}

int
bc_getbigcharpos (int *big, int x, int y, int *value)
{
  if (!big || !value || x < 0 || x > 7 || y < 0 || y > 7)
    return -1;
  int bit = x * 8 + y;
  int index = bit / 32;
  int shift = bit % 32;
  *value = (big[index] >> shift) & 1;
  return 0;
}

int
bc_printbigchar (int big[2], int x, int y, enum colors fg, enum colors bg)
{
  printf ("\033[%d;%dm", 30 + fg, 40 + bg);
  printf ("\033(0");

  for (int i = 0; i < 8; ++i)
    {
      printf ("\033[%d;%dH", x + i, y);
      for (int j = 0; j < 8; ++j)
        {
          int value;
          bc_getbigcharpos (big, i, j, &value);
          printf ("%c", value ? 'a' : ' ');
        }
    }

  printf ("\033(B");
  printf ("\033[0m");
  return 0;
}

int
bc_bigcharwrite (int fd, int *big, int count)
{
  if (fd < 0 || !big || count <= 0)
    return -1;
  ssize_t res = write (fd, big, count * 2 * sizeof (int));
  return (res == count * 2 * sizeof (int)) ? 0 : -1;
}

int
bc_bigcharread (int fd, int *big, int need_count, int *count)
{
  if (fd < 0 || !big || need_count <= 0 || !count)
    return -1;
  ssize_t res = read (fd, big, need_count * 2 * sizeof (int));
  if (res < 0)
    return -1;
  *count = res / (2 * sizeof (int));
  return 0;
}
