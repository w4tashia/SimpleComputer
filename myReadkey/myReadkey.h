#ifndef MYREADKEY_H
#define MYREADKEY_H

#include <termios.h>
#include <unistd.h>

enum keys {
    KEY_NONE,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_ENTER,
    KEY_ESC,
    KEY_F5,
    KEY_F6,
    KEY_L,
    KEY_S,
    KEY_I,
    KEY_OTHER
};

int  rk_mytermsave(void);
int  rk_mytermrestore(void);
int  rk_mytermregime(int regime, int vtime, int vmin, int echo, int sigint);
int  rk_readkey(enum keys *key);
int  rk_readvalue(int *value, int timeout);

#endif