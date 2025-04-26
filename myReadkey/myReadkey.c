#include "myReadkey.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct termios saved_term;

int
rk_mytermsave (void)
{
  return tcgetattr (STDIN_FILENO, &saved_term);
}

int
rk_mytermrestore (void)
{
  return tcsetattr (STDIN_FILENO, TCSANOW, &saved_term);
}

int
rk_mytermregime (int regime, int vtime, int vmin, int echo, int sigint)
{
  struct termios term;
  if (tcgetattr (STDIN_FILENO, &term) != 0)
    return -1;

  if (regime == 0)
    term.c_lflag &= ~ICANON;
  else
    term.c_lflag |= ICANON;

  if (echo == 0)
    term.c_lflag &= ~ECHO;
  else
    term.c_lflag |= ECHO;

  if (sigint == 0)
    term.c_lflag &= ~ISIG;
  else
    term.c_lflag |= ISIG;

  term.c_cc[VTIME] = vtime;
  term.c_cc[VMIN] = vmin;

  return tcsetattr (STDIN_FILENO, TCSANOW, &term);
}

int
rk_readkey (enum keys *key)
{
  char buf[8] = { 0 };
  ssize_t n = read (STDIN_FILENO, buf, sizeof (buf));
  if (n <= 0)
    {
      *key = KEY_NONE;
      return 0;
    }

  if (buf[0] == '\033')
    {
      if (n >= 3 && buf[1] == '[')
        {
          switch (buf[2])
            {
            case 'A':
              *key = KEY_UP;
              return 0;
            case 'B':
              *key = KEY_DOWN;
              return 0;
            case 'C':
              *key = KEY_RIGHT;
              return 0;
            case 'D':
              *key = KEY_LEFT;
              return 0;
            case '1':
              if (n >= 5 && buf[3] == '5' && buf[4] == '~')
                {
                  *key = KEY_F5;
                  return 0;
                }
              if (n >= 5 && buf[3] == '7' && buf[4] == '~')
                {
                  *key = KEY_F6;
                  return 0;
                }
              break;
            }
        }
      if (buf[1] == 0)
        {
          *key = KEY_ESC;
          return 0;
        }
    }
  else if (buf[0] == '\n' || buf[0] == '\r')
    {
      *key = KEY_ENTER;
      return 0;
    }
  else if (buf[0] == 'l' || buf[0] == 'L')
    {
      *key = KEY_L;
      return 0;
    }
  else if (buf[0] == 's' || buf[0] == 'S')
    {
      *key = KEY_S;
      return 0;
    }
  else if (buf[0] == 'i' || buf[0] == 'I')
    {
      *key = KEY_I;
      return 0;
    }
  else if (buf[0] == 'r' || buf[0] == 'R')
    {
      *key = KEY_R;
      return 0;
    }
  else if (buf[0] == 't' || buf[0] == 'T')
    {
      *key = KEY_T;
      return 0;
    }

  *key = KEY_OTHER;
  return 0;
}

int
rk_readvalue (int *value, int timeout)
{
  rk_mytermregime (0, timeout, 0, 0, 0);

  char buf[64] = { 0 };
  int i = 0;
  char ch;

  while (1)
    {
      ssize_t n = read (STDIN_FILENO, &ch, 1);
      if (n <= 0)
        {
          continue;
        }

      if (ch == '\n' || ch == '\r')
        {
          write (STDOUT_FILENO, "\n", 1);
          break;
        }

      if ((ch >= '0' && ch <= '9') || ch == '+' || ch == '-')
        {
          if (i < (int)sizeof (buf) - 1)
            {
              buf[i++] = ch;
              write (STDOUT_FILENO, &ch, 1);
            }
        }
      else if ((unsigned char)ch == 127 || ch == '\b')
        {
          if (i > 0)
            {
              i--;
              write (STDOUT_FILENO, "\b \b", 3);
            }
        }
    }

  rk_mytermrestore ();

  buf[i] = '\0';
  if (i == 0)
    {
      return -1;
    }

  *value = atoi (buf);
  return i;
}