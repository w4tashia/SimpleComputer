#include "mySimpleComputer.h"
#include "myTerm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>

int currentCellIndex = 0;

#define KEY_UP    65
#define KEY_DOWN  66
#define KEY_RIGHT 67
#define KEY_LEFT  68

extern int currentCellIndex;

int mt_getch(void) {
    int ch;
    struct termios oldt, newt;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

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
    int is_negative = (value & 0x4000);
    int signed_val;
    unsigned int display_value;
    
    if (is_negative) {

        display_value = (~value) & 0x7FFF;
        signed_val = -(0x3FFF - (value & 0x3FFF));
    } else {
        display_value = value;
        signed_val = value;
    }

    char sign = is_negative ? '-' : '+';

        printf("%c%04X ", sign, value & 0x7FFF);
    } else {
        printf(" ");
    }
    mt_setdefaultcolor();
}



void printCells(void) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 13; j++) {
            int address = i * 13 + j;
            if (address == currentCellIndex) {
                printCell(address, YELLOW, BLUE);
            } else {
                printCell(address, DEFAULT, DEFAULT);
            }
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
    int startX = 18, startY = 1;
    int width = 75, height = 3;

    drawBox(startX, startY, width, height, "Редактируемая ячейка (формат)");

    int value;
    if (sc_memoryGet(currentCellIndex, &value) == -1) {
        mt_gotoXY(startX + 1, startY + 2);
        mt_setfgcolor(RED);
        printf("Ошибка чтения ячейки");
        mt_setdefaultcolor();
        return;
    }

    mt_gotoXY(startX + 1, startY + 2);
    printf(" dec: %+d ", value);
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

    printf ("%d\n", accumulator);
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
        char sign = (value & 0x4000) ? '-' : '+';
        int absval = value & 0x3FFF;
        if (sc_memoryGet(address, &value) == -1) {
            mt_gotoXY(startX + 1 + i, startY + 2);
            printf("ERROR");
            continue;
        }
        mt_gotoXY(startX + 1 + i, startY + 2);
        printf("%02d> %c%04X", address, sign, absval);        
    }
}

void printSelectedCell(void) {
    int startX = 18, startY = 2;
    int width = 100, height = 3;

    drawBox(startX, startY, width, height, "Выбранная ячейка");

    // Получаем значение (гарантированно 15 бит)
    unsigned int value;
    if (sc_memoryGet(currentCellIndex, (int*)&value) == -1) {
        mt_gotoXY(startX + 1, startY + 2);
        mt_setfgcolor(RED);
        printf("Ошибка чтения ячейки");
        mt_setdefaultcolor();
        return;
    }
    value &= 0x7FFF; // Жёсткая маска 15 бит

    mt_gotoXY(startX + 1, startY + 2);

    // Определяем знак и значение
    int is_negative = (value & 0x4000);
    int signed_val;
    unsigned int display_value;
    
    if (is_negative) {
        // Для отрицательных чисел:
        // 1. Дополнительный код -> обратный код (инвертируем биты, кроме знакового)
        display_value = (~value) & 0x7FFF;
        // 2. Преобразуем в десятичное
        signed_val = -(0x3FFF - (value & 0x3FFF));
    } else {
        // Для положительных чисел оставляем как есть
        display_value = value;
        signed_val = value;
    }

    char sign = is_negative ? '-' : '+';

    // Вывод всех представлений
    printf(" dec: %+d  ", (signed_val));
    printf(" |  ");
    printf("hex: %c%04X ", sign, value & 0x7FFF);
    printf(" |  ");
    printf("oct: %c%06o ", sign, value & 0x7FFF);
    printf(" |  ");
    printf("bin: ");

    // Выводим ровно 15 бит
    for (int i = 14; i >= 0; i--) {
        printf("%d", (display_value >> i) & 1);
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

        int is_negative = (value & 0x4000);
    int signed_val;
    unsigned int display_value;
    
    if (is_negative) {
        // Для отрицательных чисел:
        // 1. Дополнительный код -> обратный код (инвертируем биты, кроме знакового)
        display_value = (~value) & 0x7FFF;
        // 2. Преобразуем в десятичное
        signed_val = -(0x3FFF - (value & 0x3FFF));
    } else {
        // Для положительных чисел оставляем как есть
        display_value = value;
        signed_val = value;
    }

    char sign = is_negative ? '-' : '+';


        printf("%02d> %c%04X", addr, sign, value);
        mt_gotoXY(startX + 2 + i, startY + 2);

    }
}

// extern Modification modArr[100];
// extern int modCount;
// extern int modIndex;

void checkOutputIsTerminal() {
    if (!isatty(fileno(stdout))) {
        fprintf(stderr, "Ошибка: вывод должен быть направлен в терминал.\n");
        exit(1);
    }
}

void checkTerminalSize() {
    int rows, cols;
    if (mt_getscreensize(&rows, &cols) == -1) {
        fprintf(stderr, "Ошибка: не удалось получить размер экрана.\n");
        exit(1);
    }
    const int minRows = 25, minCols = 80;
    if (rows < minRows || cols < minCols) {
        fprintf(stderr, "Ошибка: размер экрана слишком мал. Требуется минимум %dx%d.\n", minRows, minCols);
        exit(1);
    }
}

void processKeyInput() {
    int key = mt_getch();  // Получаем нажатую клавишу

    switch(key) {
        case KEY_UP:
            if (currentCellIndex >= 10)
                currentCellIndex -= 10;
            break;
        case KEY_DOWN:
            if (currentCellIndex < 128 - 10)
                currentCellIndex += 10;
            break;
        case KEY_LEFT:
            if (currentCellIndex % 10 > 0)
                currentCellIndex -= 1;
            break;
        case KEY_RIGHT:
            if (currentCellIndex % 10 < 9)
                currentCellIndex += 1;
            break;
        case 'q':  // Выход из программы по нажатию 'q'
            exit(0);
            break;
        default:
            break;
    }
}