#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEM_SIZE 128

int
opcode_of (const char *mn)
{
  if (strcmp (mn, "NOP") == 0)
    return 0x00;
  if (strcmp (mn, "CPUINFO") == 0)
    return 0x01;
  if (strcmp (mn, "READ") == 0)
    return 0x0A;
  if (strcmp (mn, "WRITE") == 0)
    return 0x0B;
  if (strcmp (mn, "LOAD") == 0)
    return 0x14;
  if (strcmp (mn, "STORE") == 0)
    return 0x15;
  if (strcmp (mn, "ADD") == 0)
    return 0x1E;
  if (strcmp (mn, "SUB") == 0)
    return 0x1F;
  if (strcmp (mn, "DIVIDE") == 0)
    return 0x20;
  if (strcmp (mn, "MUL") == 0)
    return 0x21;
  if (strcmp (mn, "JUMP") == 0)
    return 0x28;
  if (strcmp (mn, "JNEG") == 0)
    return 0x29;
  if (strcmp (mn, "JZ") == 0)
    return 0x2A;
  if (strcmp (mn, "HALT") == 0)
    return 0x2B;
  if (strcmp (mn, "AND") == 0)
    return 0x34;
  if (strcmp (mn, "OR") == 0)
    return 0x35;
  if (strcmp (mn, "RCCL") == 0)
    return 0x45;
  if (strcmp (mn, "RCCR") == 0)
    return 0x46;
  if (strcmp (mn, "MOVСR") == 0)
    return 0x4A;
  if (strcmp (mn, "ADDC") == 0)
    return 0x4B;
  return -1;
}

int
main (int argc, char *argv[])
{
  if (argc != 3)
    {
      fprintf (stderr, "Usage: sat input.sa output.o\n");
      return EXIT_FAILURE;
    }

  const char *infile = argv[1];
  const char *outfile = argv[2];

  FILE *fin = fopen (infile, "r");
  if (!fin)
    {
      perror ("fopen");
      return EXIT_FAILURE;
    }

  int memory[MEM_SIZE] = { 0 };

  char line[256];
  while (fgets (line, sizeof (line), fin))
    {
      char *p = line;
      while (isspace (*p))
        p++;
      if (*p == '\0' || *p == ';' || *p == '\n')
        continue;

      int addr = strtol (p, &p, 16);
      if (addr < 0 || addr >= MEM_SIZE)
        {
          fprintf (stderr, "Invalid address %d\n", addr);
          continue;
        }

      while (isspace (*p))
        p++;

      if (*p == '=')
        {
          p++;
          while (isspace (*p))
            p++;
          int val = strtol (p, NULL, 10);
          if (val < 0)
            memory[addr] = (1 << 14) | (abs (val) & 0x3FFF);
          else
            memory[addr] = val & 0x7FFF;
        }
      else
        {
          char mnemonic[16];
          int operand;
          if (sscanf (p, "%15s %x", mnemonic, &operand) < 2)
            {
              fprintf (stderr, "Syntax error: %s", line);
              continue;
            }

          int command = opcode_of (mnemonic);
          if (command < 0)
            {
              fprintf (stderr, "Unknown mnemonic '%s'\n", mnemonic);
              continue;
            }

          if (operand < 0 || operand > 127)
            {
              fprintf (stderr, "Invalid operand %d\n", operand);
              continue;
            }

          int value = (command << 7) | operand;
          memory[addr] = value & 0x7FFF;
        }
    }

  fclose (fin);

  FILE *fout = fopen (outfile, "wb");
  if (!fout)
    {
      perror ("fopen");
      return EXIT_FAILURE;
    }

  size_t written = fwrite (memory, sizeof (int), MEM_SIZE, fout);
  fclose (fout);

  if (written != MEM_SIZE)
    {
      fprintf (stderr, "Write error: only %zu values written\n", written);
      return EXIT_FAILURE;
    }

  return EXIT_SUCCESS;
}