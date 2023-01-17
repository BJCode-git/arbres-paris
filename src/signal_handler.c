#include "../include/signal_handler.h"

static /*volatile*/ int SIGNAL_BLOCKED = 0;
static struct sigaction DEFAULT_HANDLER;


void ignore_handler(int signum){
	SIGNAL_BLOCKED = signum;
}

void ignore_temporairement_signal(int signum){

	SIGNAL_BLOCKED = 0;

	struct sigaction action;
	sigemptyset(&action.sa_mask); 

	action.sa_flags = SA_RESETHAND;
	action.sa_handler = &ignore_handler;
	
	sigaction( signum, &action, &DEFAULT_HANDLER);

}

int is_signal_blocked(int signum){
	return SIGNAL_BLOCKED == signum;
}

void set_default_handler(struct sigaction *sighandler){
	memcpy(&DEFAULT_HANDLER, sighandler,sizeof(DEFAULT_HANDLER)); 
	//DEFAULT_HANDLER = sighandler;
}

void reset_signal_flag(int signum){
	SIGNAL_BLOCKED = 0;
	sigaction( signum, &DEFAULT_HANDLER, NULL);
}