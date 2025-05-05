// void printCPUcache(void) {
//     

//     mt_setfgcolor(YELLOW);
//     mt_setbgcolor(BLACK);

//     for (int i = 0; i < CACHE_LINES; ++i) {
//         mt_gotoXY(x + 1 + i, y + 1);
//         if (cache[i].valid) {
//             printf("%02d:", cache[i].tag * CACHE_WIDTH);
//         } else {
//             printf(" -- :");
//         }
//     }

//     for (int off = 0; off < CACHE_WIDTH; ++off) {
//         for (int i = 0; i < CACHE_LINES; ++i) {
//             mt_gotoXY(x + 1 + i, y + 8 + off);

//             if (!cache[i].valid) {
//                 printf("      ");
//                 continue;
//             }

//             int value = cache[i].data[off];
//             if (value == 0) {
//                 printf("      ");
//                 continue;
//             }

//             int is_negative = (value & 0x4000);
//             char sign = is_negative ? '-' : '+';

//             int raw = value & 0x3FFF;

//             int command = (raw >> 7) & 0x7F;
//             int operand = raw & 0x7F;

//             if (sc_commandDecode(raw, &command, &operand) == -1) {
//                 mt_setfgcolor(RED);
//                 printf("????? ");
//                 mt_setfgcolor(YELLOW);
//             } else {
//                 printf("%c%04X ", sign, raw);
//             }
//         }
//     }

//     mt_setfgcolor(DEFAULT);
//     mt_setbgcolor(DEFAULT);
// }
#include "myCache.h"
#include "mySimpleComputer.h"
#include "myBigChars.h"
#include "myTerm.h"

int *cache[CACHE_ROWS];

// Инициализация кэша
void cache_init() {
    srand(time(NULL));

    int index;
    int last_index[CACHE_ROWS] = {0};
    int index_exist;

    for (int i = 0; i < CACHE_ROWS;) {
        index_exist = 0;
        index = rand() % 12;

        for (int j = 0; j < CACHE_ROWS; ++j) {
            if (last_index[j] == index) {
                index_exist = 1;
                break;
            }
        }

        if (index_exist)
            continue;

        if (sc_get_line(index)) {
            cache[i] = sc_get_line(index);
            last_index[i] = index;
            i++;
        }
    }
}

void printCPUcache(void) {
    int sign, command, operand;
    int x = 19, y = 1, w = 75, h = 7;
    bc_box(x, y, h, w, MAGENTA, BLACK, "Кеш процессора", WHITE, BLACK);

    mt_setfgcolor(WHITE);

    for (int i = 0; i < CACHE_ROWS; ++i) {
        for (int j = 0; j < CACHE_COLS; ++j) {
            sc_commandDecode(cache[i][j], &sign, &command, &operand);  // Декодируем команду

            mt_gotoXY(x + i + 1, 4 + (j * 6));  // Перемещаем курсор для вывода

            if (j == 0) {
                printf("%d:", cache[i][j]);  // Печатаем адрес
            } else {
                printf("-%02x%02x", command, operand);  // Печатаем значение
            }
        }
    }
}


// Проверка наличия значения в кэше
int value_in_cache(int address) {
    for (int i = 0; i < CACHE_ROWS; ++i) {
        // Если адрес совпадает с началом блока кэша
        if (cache[i][0] == address - (address % 10)) {
            return 1;  // Значение найдено
        }
    }
    return 0;  // Значение не найдено
}

// Обновление содержимого кэша
void cache_update() {
    for (int i = 0; i < CACHE_ROWS; ++i) {
        int line = cache[i][0] / 10;  // Индекс строки, определяем по первому значению в блоке

        // Загружаем новую строку для каждой строки кэша
        if (sc_memoryGet(line * 10, cache[i])) {
            // Если строка успешно загружена, обновляем кэш
        }
    }
}
