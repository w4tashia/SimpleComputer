#include "control_unit.h"
#include "mySimpleComputer.h"
#include "myTerm.h"
#include "myReadkey.h"
#include <signal.h>
#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

volatile sig_atomic_t run_mode = 0;
volatile sig_atomic_t step_request = 0;

void start_timer(void) {
    struct itimerval it;
    it.it_interval.tv_sec  = 1;
    it.it_interval.tv_usec = 0;
    it.it_value = it.it_interval;
    setitimer(ITIMER_REAL, &it, NULL);
}

static void stop_timer(void) {
    struct itimerval it = { 0 };
    setitimer(ITIMER_REAL, &it, NULL);
}

void IRC(int signum) {
    if (signum == SIGUSR1) {
        sc_memoryInit();
        sc_accumulatorInit();
        sc_icounterInit();
        sc_regInit();
        sc_remembercellsinit();
        return;
    }

    if (!run_mode && !step_request)  
        return;

    CU();

    if (step_request) {
        step_request = 0;
    }
}

int ALU(int command, int operand) {
    int a, b, tmp;
    switch (command) {
        case 0x14:  // LOAD
            sc_memoryGet(operand, &b);
            return sc_accumulatorSet(b);

        case 0x15:  // STORE
            sc_accumulatorGet(&a);
            return sc_memorySet(operand, a);

        case 0x1E:  // ADD
            sc_accumulatorGet(&a);
            sc_memoryGet(operand, &b);
            tmp = a + b;
            if (tmp < -16384 || tmp > 16383) {
                sc_regSet(O, 1);
                return -1;
            }
            return sc_accumulatorSet(tmp);

        case 0x1F:  // SUB
            sc_accumulatorGet(&a);
            sc_memoryGet(operand, &b);
            tmp = a - b;
            if (tmp < -16384 || tmp > 16383) {
                sc_regSet(O, 1);
                return -1;
            }
            return sc_accumulatorSet(tmp);

        case 0x20:  // DIVIDE
            sc_accumulatorGet(&a);
            sc_memoryGet(operand, &b);
            if (b == 0) {
                sc_regSet(E, 1);
                return -1;
            }
            return sc_accumulatorSet(a / b);

        case 0x21:  // MUL
            sc_accumulatorGet(&a);
            sc_memoryGet(operand, &b);
            tmp = a * b;
            if (tmp < -16384 || tmp > 16383) {
                sc_regSet(O, 1);
                return -1;
            }
            return sc_accumulatorSet(tmp);

        case 0x30:
            return 0;

        case 0x31:
            return 0;

        default:
            sc_regSet(E, 1);
            return -1;
    }
}

void CU(void) {
    int ic, value, cmd, opd, acc;
    sc_icounterGet(&ic);
    sc_memoryGet(ic, &value);
    sc_commandDecode(value, &cmd, &opd);

    switch (cmd) {
        case 0x00:  // NOP
            break;

        case 0x01:  // CPUINFO
            rk_mytermrestore();
            mt_gotoXY(30, 1);
            printf("Рубцов Р. К. ИА331\nЛюбимов К. А. ИА331");
            rk_mytermregime(0, 0, 1, 0, 1);
            break;

        case 0x0A:  // READ
            {
                int val;
                rk_mytermrestore();
                mt_gotoXY(30, 1);
                printf("Input value for [%02X]: ", opd);
                if (scanf("%d", &val) == 1)
                    sc_memorySet(opd, val);
                rk_mytermregime(0, 0, 1, 0, 1);
            }
            break;

        case 0x0B:  // WRITE
            {
                int val;
                sc_memoryGet(opd, &val);

                val &= 0x7FFF;

                int signed_val = fromTwosComplement15 (val);

                rk_mytermrestore();
                mt_gotoXY(30, 1);
                printf("Value at [%02X] = %d", opd, signed_val);
                rk_mytermregime(0, 0, 1, 0, 1);
            }
            break;

        case 0x14: case 0x15:
        case 0x1E: case 0x1F:
        case 0x20: case 0x21:
        case 0x30: case 0x31:
            ALU(cmd, opd);
            break;

        case 0x28:  // JUMP
            sc_icounterSet(opd);
            break;

        case 0x29:  // JNEG
            sc_accumulatorGet(&acc);
            if (acc < 0)
                sc_icounterSet(opd);
            break;

        case 0x2A:  // JZ
            sc_accumulatorGet(&acc);
            if (acc == 0)
                sc_icounterSet(opd);
            break;

        case 0x2B:  // HALT
            if (run_mode) {
                stop_timer();
                run_mode = 0;
            }
            break;

        default:
            sc_regSet(E, 1);
            break;
    }
    sc_icounterSet((ic + 1) % MEM_SIZE);
}
