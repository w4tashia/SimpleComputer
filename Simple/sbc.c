#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>

#define MAX_LINES 256
#define MAX_VARS  26

typedef struct {
    int lineno;
    char *text;
} BasicLine;

static BasicLine program[MAX_LINES];
static int       prog_cnt = 0;

static int var_addr[MAX_VARS] = {
    [0 ... 25] = -1
};

static int var_cnt = 0;

static int basic2pc[MAX_LINES];

static int var_index(char v) {
    if (v < 'A' || v > 'Z') return -1;
    return v - 'A';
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
        if (p == q) {
            continue;
        }

        while (*p && isspace((unsigned char)*p)) p++;
        if (strncasecmp(p, "REM", 3) == 0) continue;

        program[prog_cnt].lineno = lineno;
        program[prog_cnt].text = strdup(p);
        char *t = program[prog_cnt].text;
        size_t L = strlen(t);
        while (L > 0 && isspace((unsigned char)t[L-1])) {
            t[--L] = '\0';
        }

        prog_cnt++;
    }
    fclose(f);
}


static int find_label(int lineno) {
    for (int i = 0; i < prog_cnt; i++)
        if (program[i].lineno == lineno) return i;
    return -1;
}

static int compute_pc_end(void) {
    int pc = 0;
    for (int i = 0; i < prog_cnt; i++) {
        basic2pc[i] = pc;
        char *cmd = program[i].text;
        if (strncasecmp(cmd, "INPUT", 5) == 0 ||
            strncasecmp(cmd, "OUTPUT", 6) == 0 ||
            strncasecmp(cmd, "PRINT", 5) == 0 ||
            strncasecmp(cmd, "GOTO", 4) == 0 ||
            strncasecmp(cmd, "END", 3) == 0) {
            pc += 1;
        }
        else if (strncasecmp(cmd, "IF", 2) == 0) {
            pc += 2;
        }
        else if (strncasecmp(cmd, "LET", 3) == 0) {
            pc += 3;
        }
        else {
            fprintf(stderr, "Неизвестная команда BASIC на строке %d: %s",
                    program[i].lineno, cmd);
            exit(1);
        }
    }
    return pc;
}

static int alloc_var(char v) {
    int idx = var_index(v);
    if (idx < 0) {
        fprintf(stderr, "Неверная переменная '%c'\n", v);
        exit(1);
    }
    if (var_addr[idx] == -1) {
        var_addr[idx] = prog_cnt + var_cnt;
        var_cnt++;
    }
    return var_addr[idx];
}

static void emit_sa(void) {
    int pc = compute_pc_end();

    int var_start = pc;
    for (int v = 0; v < MAX_VARS; v++) {
        if (var_addr[v] == -1) {
            var_addr[v] = var_start++;
        }
    }

    int halt_addr = pc-1;

    pc = 0;
    for (int i = 0; i < prog_cnt; i++) {
        char *cmd = program[i].text;
        char dest, v1, oper, v2;
        int target;

        if (sscanf(cmd, "INPUT %c", &dest) == 1) {
            int a = alloc_var(dest);
            printf("%02X READ %02X\n", pc++, a);
        }
        else if (sscanf(cmd, "PRINT %c", &dest) == 1 ||
                 sscanf(cmd, "OUTPUT %c", &dest) == 1) {
            int a = alloc_var(dest);
            printf("%02X WRITE %02X\n", pc++, a);
        }
        else if (sscanf(cmd, "LET %c = %c %c %c", &dest, &v1, &oper, &v2) == 4) {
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
                default:
                    fprintf(stderr, "Неизвестный оператор %c\n", oper);
                    exit(1);
            }
            printf("%02X STORE %02X\n", pc++, ad);
        }
        else if (sscanf(cmd, "IF %c = 0 GOTO %d", &v1, &target) == 2) {
            int a = alloc_var(v1);
            int lbl = find_label(target);
            if (lbl < 0) {
                fprintf(stderr, "Неизвестная метка %d\n", target);
                exit(1);
            }
            printf("%02X LOAD %02X\n", pc++, a);
            printf("%02X JZ %02X\n", pc++, basic2pc[lbl]);
        }
        else if (sscanf(cmd, "IF %c < 0 GOTO %d", &v1, &target) == 2) {
            int a = alloc_var(v1);
            int lbl = find_label(target);
            if (lbl < 0) {
                fprintf(stderr, "Неизвестная метка %d\n", target);
                exit(1);
            }
            printf("%02X LOAD %02X\n", pc++, a);
            printf("%02X JNEG %02X\n", pc++, basic2pc[lbl]);
        }
        else if (sscanf(cmd, "GOTO %d", &target) == 1) {
            int lbl = find_label(target);
            if (lbl < 0) {
                fprintf(stderr, "Неизвестная метка %d\n", target);
                exit(1);
            }
            printf("%02X JUMP %02X\n", pc++, basic2pc[lbl]);
        }
        else if (strncasecmp(cmd, "END", 3) == 0) {
            printf("%02X HALT 00\n", halt_addr);
        }
        else {
            fprintf(stderr, "Неизвестная команда: %s\n", cmd);
            exit(1);
        }
    }
}


int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: sbc program.sb > program.sa\n");
        return 1;
    }
    load_basic(argv[1]);
    compute_pc_end();
    emit_sa();
    return 0;
}