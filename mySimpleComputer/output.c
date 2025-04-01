#include "mySimpleComputer.h"
#include "myTerm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int currentCellIndex;

void drawBox(int startX, int startY, int width, int height, const char *title) {
    int i;

    mt_gotoXY(startX, startY);
    printf("+");
    for(i = 0; i < width - 2; i++)
        printf("-");
    printf("+");

    if (title && strlen(title) > 0) {
        int titleLen = strlen(title);
        int titlePos = startY + (width - titleLen) / 2;
        mt_gotoXY(startX, titlePos);
        printf("%s", title);
    }

    for(i = 1; i < height - 1; i++) {
        mt_gotoXY(startX + i, startY);
        printf("|");
        mt_gotoXY(startX + i, startY + width - 1);
        printf("|");
    }

    mt_gotoXY(startX + height - 1, startY);
    printf("+");
    for(i = 0; i < width - 2; i++)
        printf("-");
    printf("+");
}

void printCell(int address, enum colors fg, enum colors bg) {
    int rowOffset = 3 + (address / 10);
    int colOffset = 2 + (address % 10) * 6;

    mt_gotoXY(rowOffset, colOffset);
    mt_setfgcolor(fg);
    mt_setbgcolor(bg);

    int value;
    if (sc_memoryGet(address, &value) == 0) {
        int sign = (value < 0) ? '-' : '+';
        int absValue = value & 0x3FFF;

        printf("%c%04X ", sign, absValue);
    } else {
        printf(" ");
    }
    mt_setdefaultcolor();
}

void printCells(void) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 13; j++) {
            int address = i * 13 + j;
            printCell(address, (address == 0 ? WHITE : DEFAULT), (address == 0 ? RED : DEFAULT));
        }
    }
}

void printMemory(void) {
    int startX = 1, startY = 1;
    int width = 75, height = 17;

    drawBox(startX, startY, width, height, "Оперативная память");

    printCells();
}

void printCounters(void) {
    int startX = 4, startY = 80;
    int width = 24, height = 3;

    drawBox(startX, startY, width, height, "Счетчик комманд");
    mt_gotoXY(startX + 1, startY + 2);
    printf("%03d\n", icounter);
}

void printDecodedCommand(int value) {
    int startX = 18, startY = 1;
    int width = 75, height = 3;

    drawBox(startX, startY, width, height, "Редактируемая ячейка (формат)");
    mt_gotoXY(startX + 1, startY + 2);

    printf(" Decimal: %d ", value);
    printf(" Octal: %o ", value);
    printf(" Hexadecimal: %X ", value);
    printf(" Binary: ");
    for (int i = 15; i >= 0; i--) {
        printf("%d", (value >> i) & 1);
    }
    printf(" ");
}

void printEncodedCommand(int sign, int command, int operand) {
    int startX = 4, startY = 108;
    int width = 20, height = 3;

    drawBox(startX, startY, width, height, "Команда");

    mt_gotoXY(startX + 1, startY + 2);

    printf("  %s  ", (sign ? "-" : "+"));
    printf("%02X : ", command);
    printf("%02X", operand);
}

void printEditableCell(void) {
    mt_gotoXY(15, 50);
    printf("Editable Cell: Not yet implemented\n");
}

void printFormats(void) {
    mt_gotoXY(16, 50);
    printf("Formats: DEC | OCT | HEX | BIN\n");
}

void printFlags(void) {
    int startX = 1, startY = 108;
    int width = 20, height = 3;

    drawBox(startX, startY, width, height, "Флаги");
    mt_gotoXY(startX + 1, startY + 2);

    int flagP, flag0, flagT, flagM, flagE;
    sc_regGet(FLAG_OVERFLOW, &flagP);
    sc_regGet(FLAG_DIVZERO, &flag0);  
    sc_regGet(FLAG_OUTMEMORY, &flagT);
    sc_regGet(FLAG_INVALIDCMD, &flagM);
    sc_regGet(FLAG_IGNORE, &flagE);
    printf(" %c  %c  %c  %c  %c", 
           flagP ? 'P' : '_', 
           flag0 ? '0' : '_', 
           flagM ? 'M' : '_',  
           flagT ? 'T' : '_',  
           flagE ? 'E' : '_');
}

void printAccumulator(void) {
    int startX = 1, startY = 80;
    int width = 24, height = 3;

    drawBox(startX, startY, width, height, "Аккумулятор");

    mt_gotoXY(startX + 1, startY + 2);

    printf ("Аккумулятор: %d\n", accumulator);
}

void printCommand(void) {
    int startX = 5, startY = 133;
    int width = 24, height = 3;

    drawBox(startX, startY, width, height, "Команда");

    int icounter;
    if (sc_icounterGet(&icounter) == -1) {
        mt_gotoXY(startX + 1, startY + 2);
        mt_setfgcolor(RED);
        printf("Error");
        mt_setdefaultcolor();
        return;
    }

    int value;
    if (sc_memoryGet(icounter, &value) == -1) {
        mt_gotoXY(startX + 1, startY + 2);
        mt_setfgcolor(RED);
        printf("Error");
        mt_setdefaultcolor();
        return;
    }

    int opcode, operand, sign;
    if (sc_commandDecode(value, &sign, &opcode, &operand) == -1) {
        mt_gotoXY(startX + 1, startY + 2);
        mt_setfgcolor(RED);
        printf("Invalid command");
        mt_setdefaultcolor();
        return;
    }

    mt_gotoXY(startX + 1, startY + 2);
    printf("%c%02X:%02X", sign ? '-' : '+', opcode, operand);
}

void printInputOutput(void) {
    int startX = 8, startY = 105;
    int width = 24, height = 6;

    drawBox(startX, startY, width, height, "IN—OUT");

    for (int i = 0; i < 4; i++) {
        int address = rand() % 128;
        int value;
        if (sc_memoryGet(address, &value) == -1) {
            mt_gotoXY(startX + 1 + i, startY + 2);
            printf("ERROR");
            continue;
        }
        mt_gotoXY(startX + 1 + i, startY + 2);
        printf("%04d: +%04X", address, value);
    }
}

void printSelectedCell(int cellIndex) {
    int startX = 18, startY = 2;
    int width = 100, height = 3;

    drawBox(startX, startY, width, height, "Выбранная ячейка");

    int value;
    if (sc_memoryGet(cellIndex, &value) == -1) {
        mt_gotoXY(startX + 1, startY + 2);
        mt_setfgcolor(RED);
        printf("Ошибка чтения ячейки");
        mt_setdefaultcolor();
        return;
    }

    mt_gotoXY(startX + 1, startY + 2);
    printf(" dec: %+d  ", value);
    printf(" |  ");
    printf("hex: %04X  ", (unsigned int)abs(value));
    printf(" |  ");
    printf("oct: %06o  ", (unsigned int)abs(value));
    printf(" |  ");
    printf("bin: ");
    printf("%d", (value < 0) ? 1 : 0);
    for (int i = 13; i >= 0; i--) {
        printf("%d", (abs(value) >> i) & 1);
    }
}

void printInstructionCounter(void) {
    int startX = 5, startY = 105;
    int width = 24, height = 3;

    drawBox(startX, startY, width, height, "Счетчик Команд");

    int ic;
    if (sc_icounterGet(&ic) == 0) {
        mt_gotoXY(startX + 1, startY + 2);
        printf("Т: 00");
        mt_gotoXY(startX + 1, startY + 8);
        printf("IC: +%04X", ic);
    }
}

void remembercells(void) {
    int startX = 8, startY = 80;
    int width = 48, height = 10;

    drawBox(startX, startY, width, height, "IN--OUT");
    mt_gotoXY(startX + 1, startY + 2);

    int oldest = (modCount == MOD_BUFFER_SIZE) ? modIndex : 0;
    for (int i = 0; i < modCount; i++) {
        int idx = (oldest + i) % MOD_BUFFER_SIZE;
        int addr = modArr[idx].address;
        int value = modArr[idx].value;
        int maskedValue = value & 0x3FFF;
        printf("%02d> +%04X", addr, maskedValue);
        mt_gotoXY(startX + 2 + i, startY + 2);
    }
}
