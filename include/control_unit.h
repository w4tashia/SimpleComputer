#ifndef CONTROL_UNIT_H
#define CONTROL_UNIT_H

#include <signal.h>

extern volatile sig_atomic_t run_mode;
extern volatile sig_atomic_t step_request;

void CU (void);
int ALU (int command, int operand);
void IRC (int signum);
void start_timer (void);
void stop_timer (void);
void signal_handler (int signo);

#endif