#include "../myBigChars/myBigChars.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define FONT_SIZE 20

int bigchars[FONT_SIZE][2] = { { 0xC3C3C37E, 0x7EC3C3C3 }, // 0
                               { 0x18181E1C, 0x18181818 }, // 1
                               { 0xC0C3663C, 0xFF061860 }, // 2
                               { 0x7EC0C07E, 0x7EC0C0C0 }, // 3
                               { 0xFFC3C3C3, 0xC0C0C0C0 }, // 4
                               { 0x7F0303FF, 0x7FC0C0C0 }, // 5
                               { 0x7F03037E, 0x7EC3C3C3 }, // 6
                               { 0x3060C0FF, 0x0C0C0C18 }, // 7
                               { 0x7EC3C37E, 0x7EC3C3C3 }, // 8
                               { 0xC3C3C37E, 0x7EC0C0FE }, // 9
                               { 0xC3C36618, 0xC3C3FFC3 }, // A
                               { 0x1F63637F, 0x7F636363 }, // B
                               { 0x03C3C37E, 0x7EC3C303 }, // C
                               { 0xC3C3633F, 0x3F63C3C3 }, // D
                               { 0xFF0303FF, 0xFF030303 }, // E
                               { 0xFF0303FF, 0x03030303 }, // F
                               { 0x18181800, 0x181818ff }, // + (index 16)
                               { 0x00000000, 0x00000000 }, // space (index 17)
                               { 0x00000000, 0x000000ff }, // - (index 18)
                               { 0x00000000, 0x00000000 } };

void
write_font ()
{
  int fd = open ("font.bin", O_WRONLY | O_CREAT | O_TRUNC, 0666);
  if (fd < 0)
    {
      perror ("open");
      exit (1);
    }
  if (write (fd, bigchars, sizeof (bigchars)) != sizeof (bigchars))
    {
      perror ("write");
      close (fd);
      exit (1);
    }

  close (fd);
  printf ("Шрифт записан в font.bin\n");
}

void
load_font ()
{
  int fd = open ("font.bin", O_RDONLY);
  if (fd < 0)
    {
      perror ("font.bin");
      exit (1);
    }
  int count;
  if (bc_bigcharread (fd, (int *)bigchars, FONT_SIZE, &count) != 0
      || count != FONT_SIZE)
    {
      perror ("read font");
      close (fd);
      exit (1);
    }
  close (fd);
}
