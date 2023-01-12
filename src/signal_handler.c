#include "../include/signal_handler.h"

volatile int SIGNAL_BLOCKED = 0;
struct sigaction OLD_HANDLER;


void ignore_handler(int signum){
	SIGNAL_BLOCKED = signum;
}

void ignore_temporairement_signal(int signum){

	SIGNAL_BLOCKED = 0;

	struct sigaction action;
	sigemptyset(&action.sa_mask); 

	action.sa_flags = SA_RESETHAND;
	action.sa_handler = &ignore_handler;
	
	sigaction( signum, &action, &OLD_HANDLER);

}

int is_signal_blocked(int signum){
	return SIGNAL_BLOCKED == signum;
}

void set_default_handler(struct sigaction *sighandler){
	memcpy(&OLD_HANDLER, sighandler,sizeof(OLD_HANDLER)); 
	//OLD_HANDLER = sighandler;
}

void reset_signal_flag(int signum){
	SIGNAL_BLOCKED = 0;
	sigaction( signum, &OLD_HANDLER, NULL);
}