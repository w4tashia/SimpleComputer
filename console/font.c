#include "../include/myBigChars.h"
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