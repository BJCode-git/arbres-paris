/**
 * \file signal_handler.h
 * \brief Gestion des signaux 
 * \author Brelot Julien
 * 
 * Permet de gérer l'interruption SIGINT.
 */

#ifndef SIGNAL_HANDLER_H
#define SIGNAL_HANDLER_H
#include <signal.h>
#include <unistd.h>
#include <string.h>
//#define  _POSIX_C_SOURCE  199309L

extern volatile int SIGNAL_BLOCKED;
extern struct sigaction OLD_HANDLER; 


void ignore_temporairement_signal(int signum);
int is_signal_blocked(int signum);
void set_default_handler(struct sigaction *sighandler);
void reset_signal_flag(int signum);

#endif