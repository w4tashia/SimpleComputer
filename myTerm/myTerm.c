#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include "myTerm.h"

int mt_clrscr(void) {
    printf("\033[2J");
    return 0;
}

int mt_gotoXY(int x, int y) {
    printf("\033[%d;%dH", x, y);
    return 0;
}

int mt_getscreensize(int *rows, int *cols) {
    printf("\033[s"); 
    printf("\033[999;999H"); 
    printf("\033[6n"); 
    fflush(stdout);

    int r, c;
    if (scanf("\033[%d;%dR", &r, &c) != 2) {
        fprintf(stderr, "Ошибка: не удалось получить размер экрана.\n");
        return -1;
    }

    printf("\033[u");
    fflush(stdout);

    *rows = r;
    *cols = c;
    return 0;
}

int mt_setfgcolor(enum colors color) {
    if (color >= BLACK && color <= WHITE) {
        printf("\033[3%dm", color);
    } else if (color == DEFAULT) {
        printf("\033[39m");
    }
    return 0;
}

int mt_setbgcolor(enum colors color) {
    if (color >= BLACK && color <= WHITE) {
        printf("\033[4%dm", color);
    } else if (color == DEFAULT) {
        printf("\033[49m");
    }
    return 0;
}

int mt_setdefaultcolor(void) {
    printf("\033[0m");
    return 0;
}

int mt_setcursorvisible(int value) {
    if (value) {
        printf("\033[?25h"); 
    } else {
        printf("\033[?25l");
    }
    return 0;
}
void mt_setinverse() {
    printf("\033[7m");
}

void mt_unsetinverse() {
    printf("\033[27m");
}

int mt_delline(void) {
    printf("\033[2K");
    return 0;
}