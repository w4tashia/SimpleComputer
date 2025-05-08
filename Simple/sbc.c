#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>

#define MAX_LINES 128
#define MAX_VARS  26

typedef struct {
    int lineno;
    char *text;
} BasicLine;

static BasicLine program[MAX_LINES];
static int       prog_cnt = 0;
static int var_addr[MAX_VARS] = { [0 ... 25] = -1 };
static int var_cnt = 0;
static int basic2pc[MAX_LINES];

static int var_index(char v) {
    return (v >= 'A' && v <= 'Z') ? v - 'A' : -1;
}

// Симуляция генерации: возвращает, сколько инструкций сгенерируется и
// заполняет basic2pc[i] = pc по факту.
static void first_pass(void) {
    int pc = 0;
    for (int i = 0; i < prog_cnt; i++) {
        basic2pc[i] = pc;
        char *cmd = program[i].text;
        char dest, v1, oper, v2;
        int target;
        if (sscanf(cmd, "INPUT %c", &dest) == 1 ||
            sscanf(cmd, "PRINT %c", &dest) == 1 ||
            sscanf(cmd, "OUTPUT %c", &dest) == 1 ||
            sscanf(cmd, "GOTO %d", &target) == 1 ||
            strncasecmp(cmd, "END", 3) == 0) {
            pc += 1;
        }
        else if (strncasecmp(cmd, "IF", 2) == 0) {
            pc += 2;
        }
        else if (sscanf(cmd, "LET %c = %c %c %c", &dest, &v1, &oper, &v2) == 4) {
            // LOAD, OP, STORE
            pc += 3;
        }
        else {
            fprintf(stderr, "Unknown cmd in first_pass: %s\n", cmd);
            exit(1);
        }
    }
}

static void load_basic(const char *fname) {
    FILE *f = fopen(fname, "r");
    if (!f) { perror("open basic"); exit(1); }
    char buf[256];
    while (fgets(buf, sizeof(buf), f)) {
        char *p = buf;
        while (*p && isspace((unsigned char)*p)) p++;
        if (!*p || *p == '\n') continue;
        char *q = p;
        int lineno = strtol(p, &p, 10);
        if (p == q) continue;
        while (*p && isspace((unsigned char)*p)) p++;
        if (strncasecmp(p, "REM", 3) == 0) continue;
        program[prog_cnt].lineno = lineno;
        program[prog_cnt].text = strdup(p);
        size_t L = strlen(program[prog_cnt].text);
        while (L && isspace((unsigned char)program[prog_cnt].text[L-1]))
            program[prog_cnt].text[--L] = '\0';
        prog_cnt++;
    }
    fclose(f);
}

static int find_label(int lineno) {
    for (int i = 0; i < prog_cnt; i++)
        if (program[i].lineno == lineno) return i;
    return -1;
}

static int alloc_var(char v) {
    int idx = var_index(v);
    if (idx < 0) { fprintf(stderr, "Invalid var '%c'\n", v); exit(1); }
    if (var_addr[idx] == -1) var_addr[idx] = var_cnt++;
    return var_addr[idx];
}

static void emit_sa(void) {
    // 1. Подсчёт адресов команд (pc для каждой строки)
    first_pass();
    // 2. Выделение адресов для переменных
    int total_pc = basic2pc[prog_cnt-1] + 1; // после последней команды
    for (int v = 0; v < MAX_VARS; v++)
        if (var_addr[v] == -1) var_addr[v] = total_pc++;
    // 3. Генерация кода
    int pc = 0;
    for (int i = 0; i < prog_cnt; i++) {
        char *cmd = program[i].text;
        char dest, v1, oper, v2;
        int target;
        if (sscanf(cmd, "INPUT %c", &dest) == 1) {
            int a = alloc_var(dest);
            printf("%02X READ %02X\n", pc++, a);
        } else if (sscanf(cmd, "PRINT %c", &dest) == 1 ||
                   sscanf(cmd, "OUTPUT %c", &dest) == 1) {
            int a = alloc_var(dest);
            printf("%02X WRITE %02X\n", pc++, a);
        } else if (sscanf(cmd, "LET %c = %c %c %c", &dest, &v1, &oper, &v2) == 4) {
            int a1 = alloc_var(v1);
            int a2 = alloc_var(v2);
            int ad = alloc_var(dest);
            printf("%02X LOAD %02X\n", pc++, a1);
            switch (oper) {
                case '+': printf("%02X ADD %02X\n", pc++, a2); break;
                case '-': printf("%02X SUB %02X\n", pc++, a2); break;
                case '*': printf("%02X MUL %02X\n", pc++, a2); break;
                case '/': printf("%02X DIVIDE %02X\n", pc++, a2); break;
                case '&': printf("%02X AND %02X\n", pc++, a2); break;
                case '|': printf("%02X OR %02X\n", pc++, a2); break;
                case '<': printf("%02X RCCL %02X\n", pc++, a2); break;
                case '>': printf("%02X RССК %02X\n", pc++, a2); break;
            }
            printf("%02X STORE %02X\n", pc++, ad);
        } else if (sscanf(cmd, "IF %c = 0 GOTO %d", &v1, &target) == 2) {
            int a = alloc_var(v1);
            int lbl = find_label(target);
            printf("%02X LOAD %02X\n", pc++, a);
            printf("%02X JZ %02X\n", pc++, basic2pc[lbl]);
        } else if (sscanf(cmd, "IF %c < 0 GOTO %d", &v1, &target) == 2) {
            int a = alloc_var(v1);
            int lbl = find_label(target);
            printf("%02X LOAD %02X\n", pc++, a);
            printf("%02X JNEG %02X\n", pc++, basic2pc[lbl]);
        } else if (sscanf(cmd, "GOTO %d", &target) == 1) {
            int lbl = find_label(target);
            printf("%02X JUMP %02X\n", pc++, basic2pc[lbl]);
        } else if (strncasecmp(cmd, "END", 3) == 0) {
            // HALT используется как обычная команда, pc уже указывает на нужное место
            printf("%02X HALT 00\n", pc++);
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "Usage: sbc program.sb > program.sa\n"); return 1; }
    load_basic(argv[1]);
    emit_sa();
    return 0;
}
