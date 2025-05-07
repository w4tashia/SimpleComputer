#include "control_unit.h"
#include "control.h"
#include "myReadkey.h"
#include "mySimpleComputer.h"
#include "myTerm.h"
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include "myCache.h"

extern int t_value;
volatile sig_atomic_t run_mode = 0;
volatile sig_atomic_t step_request = 0;
extern int currentCellIndex;

void start_timer(void) {
    struct itimerval it = { .it_interval = {.tv_sec = 0, .tv_usec = 500000},
                             .it_value    = {.tv_sec = 0, .tv_usec = 500000} };
    setitimer(ITIMER_REAL, &it, NULL);
}

void stop_timer(void) {
    struct itimerval it = {0};
    setitimer(ITIMER_REAL, &it, NULL);
}

void clearLine(int row) {
    mt_gotoXY(row, 1);
    printf("                                                                                        ");
    mt_gotoXY(row, 1);
    fflush(stdout);
}

void IRC(int signum) {
    if (signum == SIGUSR1) {
        sc_memoryInit();
        sc_accumulatorInit();
        sc_icounterInit();
        sc_regInit();
        sc_remembercellsinit();
        sc_tickSet(5);
        return;
    }

    sc_regGet(T, &t_value);
    if (t_value && !step_request) return;

    int ticks;
    sc_tickGet(&ticks);
    if (ticks > 0) {
        sc_tickSet(ticks - 1);
        return;
    }

    mt_clrscr();
    printMemory();
    printFlags();
    printCommandList();
    printCPUcache();
    printDecodedCommand();
    remembercells();
    printAccumulator();
    printEncodedCommand();
    printCounters();
    printEditableCell();
    fflush(stdout);

    CU();

    if (step_request) step_request = 0;
}

int ALU(int command, int operand) {
    int a, b, tmp;
    sc_accumulatorGet(&a);
    cache_read(operand, &b);
    if (b & 0x4000) b |= ~0x7FFF;

    switch (command) {
        case 0x14: // LOAD
            return sc_accumulatorSet(b);
        case 0x15: // STORE
            return cache_write(operand, a);
        case 0x1E: // ADD
            tmp = a + b;
            if (tmp < -16384) { tmp = -16384; sc_regSet(P, 1); }
            else if (tmp > 16383) { tmp = 16383; sc_regSet(P, 1); }
            return sc_accumulatorSet(tmp);
        case 0x1F: // SUB
            tmp = a - b;
            if (tmp < -16384) { tmp = -16384; sc_regSet(P, 1); }
            else if (tmp > 16383) { tmp = 16383; sc_regSet(P, 1); }
            return sc_accumulatorSet(tmp);
        case 0x20: // DIVIDE
            if (b == 0) {
                sc_regSet(O, 1);
                return -1;
            }
            return sc_accumulatorSet(a / b);
        case 0x21: // MUL
            tmp = a * b;
            if (tmp < -16384 || tmp > 16383) {
                sc_regSet(O, 1);
                return -1;
            }
            return sc_accumulatorSet(tmp);
        case 0x34: // BITWISE AND
            tmp = a & b;
            tmp &= 0x7FFF;
            if (tmp & 0x4000) tmp |= ~0x7FFF;
            return sc_accumulatorSet(tmp);
        case 0x35: // BITWISE OR
            tmp = a | b;
            tmp &= 0x7FFF;
            if (tmp & 0x4000) tmp |= ~0x7FFF;
            return sc_accumulatorSet(tmp);
        case 0x4B: { // ADDC
            int ptr_addr, val1, val2, result;
            int sign, cmda, opda;
            sc_accumulatorGet(&ptr_addr);
            sc_commandDecode(ptr_addr, &sign, &cmda, &opda);
            opda &= 0x7F;
            if (cache_read(opda, &val2) != 0 || cache_read(operand, &val1) != 0) {
                sc_regSet(E, 1);
                break;
            }
            result = val1 + val2;
            if (result < -16384 || result > 16383) {
                sc_regSet(P, 1);
                result = (result < 0) ? -16384 : 16383;
            }
            return sc_accumulatorSet(result);
        }
        case 0x45: // RCCL
        {
            int ic, raw, cmd, opd, sign;
            sc_icounterGet(&ic);
            cache_read(ic, &raw);
            sc_commandDecode (raw, &sign, &cmd, &opd);
            int shift, value;
            sc_accumulatorGet(&shift);
            int opda, cmda, signa;
            sc_commandDecode (shift, &signa, &cmda, &opda);
            opda &= 0xF;
            
            if(cache_read(opd, &value)) {
                sc_regSet(E, 1);
                break;
            }
            // value &= 0x7FFF;

            mt_gotoXY(27,1);
            
            for(int i = 0; i < opda; i++) {
                int high_bit = (value >> 14) & 1;
                value = ((value << 1) & 0x7FFE) | high_bit;
                printf("%d   %d \n", opda, value);
            }
            
            if(value & 0x4000) value |= ~0x7FFF;
            sc_accumulatorSet(value);
        } break;

        case 0x46: // RCCR
        {
            int ic, raw, cmd, opd, sign;
            sc_icounterGet(&ic);
            cache_read(ic, &raw);
            sc_commandDecode (raw, &sign, &cmd, &opd);
            int shift, value;
            sc_accumulatorGet(&shift);
            int opda, cmda, signa;
            sc_commandDecode (shift, &signa,&cmda, &opda);
            opda &= 0xF;
            
            if(cache_read(opd, &value)) {
                sc_regSet(E, 1);
                break;
            }
            
            for(int i = 0; i < opda; i++) {
                int low_bit = value & 1;
                value = (value >> 1) | (low_bit << 14);
            }
            
            if(value & 0x4000) value |= ~0x7FFF;
            sc_accumulatorSet(value);
        } break;


        default:
            sc_regSet(E, 1);
            return -1;
    }
    return 0;
}

void CU(void) {
    sc_regSet(P, 0);
    sc_regSet(O, 0);
    sc_regSet(M, 0);

    int ic, raw, cmd, opd, sign;
    sc_icounterGet(&ic);
    cache_peek(ic, &raw);
    sc_commandDecode(raw, &sign, &cmd, &opd);

    sc_regGet(T, &t_value);
    bool jumped = false;
    bool was_running = !t_value;

    switch (cmd) {
        case 0x00: // NOP
            mt_clrscr();
            break;
        case 0x01: // CPUINFO
            clearLine(27);
            clearLine(28);
            mt_gotoXY(27,1); printf("Рубцов Р. К. ИА331");
            mt_gotoXY(28,1); printf("Любимов К. А. ИА331");
            fflush(stdout);
            break;
        case 0x0A: { // READ
            int newval;
        
            if (was_running) {
                sc_regSet(T, 1);
                stop_timer();
                signal(SIGALRM, SIG_IGN);
            }
        
            clearLine(27);
        
            if (was_running) {
                signal(SIGALRM, IRC);
                sc_regSet(T, 0);
                start_timer();
            }
            if (sc_editcurrentcell(opd, &newval) == 0)
                cache_write(opd, newval);
        
            printMemory();   printFlags();      printCommandList();
            printCPUcache(); printDecodedCommand(); remembercells();
            printAccumulator(); printEncodedCommand(); printCounters();
            printEditableCell();
            break;
        }
            
        case 0x0B: { // WRITE
            clearLine(27);
            int acc, sign, cmda, opda;
            cache_read(opd, &acc);
            sc_commandDecode(acc, &sign, &cmda, &opda);

            mt_gotoXY(27,1);
            printf("Значение ячейки [%02X] = %c%02X%02X", opd, sign ? '-' : '+', cmda, opda);
            fflush(stdout);
        } break;
        case 0x28: // JUMP
            sc_icounterSet(opd);
            currentCellIndex = opd;
            jumped = true;
            break;
        case 0x29: // JNEG
            {
                int acc;
                sc_accumulatorGet(&acc);
                if (acc < 0) { sc_icounterSet(opd); currentCellIndex = opd; jumped = true; }
            }
            break;
        case 0x2A: // JZ
            {
                int acc;
                sc_accumulatorGet(&acc);
                if (acc == 0) { sc_icounterSet(opd); currentCellIndex = opd; jumped = true; }
            }
            break;
        case 0x2B: // HALT
            sc_regGet(T, &t_value);
            if (!t_value) { stop_timer(); sc_regSet(T, 1); jumped = true;}
            break;
        case 0x48: { // MOVR
            int dest_addr;
            int src_value;
            int opda, cmda, signa;
            
            sc_accumulatorGet(&dest_addr);
            sc_commandDecode (dest_addr, &signa, &cmda, &opda);
            
            if (dest_addr < 0 || dest_addr >= MEM_SIZE) {
                sc_regSet(E, 1);
                break;
            }
            
            if (cache_read(opda, &src_value) != 0) {
                sc_regSet(E, 1);
                break;
            }
            
            if (cache_write(opd, src_value) != 0) {
                sc_regSet(E, 1);
            } else{
                cache_write(opda, 0);
            }
            
                } break;
        
        case 0x4A: // MOVCR
            int dest_addr;
            int src_value;
            int opda, cmda, signa;
            
            sc_accumulatorGet(&dest_addr);
            sc_commandDecode (dest_addr, &signa, &cmda, &opda);
            
            if (dest_addr < 0 || dest_addr >= MEM_SIZE) {
                sc_regSet(E, 1);
                break;
            }
            
            if (cache_read(opda, &src_value) != 0) {
                sc_regSet(E, 1);
                break;
            }
            
            if (cache_write(opd, src_value) != 0) {
                sc_regSet(E, 1);
            } else{
                cache_write(opda, 0);
            }
            break;

        default:
            if (cmd < 0x50) {
                ALU(cmd, opd);
            } else {
                sc_regSet(E, 1);
            }
    }

    if (!jumped) {
        int next = (ic + 1) % MEM_SIZE;
        sc_icounterSet(next);
    }
}