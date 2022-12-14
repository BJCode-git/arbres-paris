
/* Standard library */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#define SIGNAL(signum, handler){\
  if(signal((signum), (handler)) == SIG_ERR) {\
    perror("Tentative de récupération de l'erreur échouée \n");\
    exit(2);\
  }\
} 
 
/* Personnal headers */

	#include "include/parse_cmd.h"
	#include "include/parse_files.h"
	#include "include/SDL.h"

Options options;
Graphe graphe;

void interrupt_handler(int signum){
	clean_exit_on_sig(signum,&options,&graphe);
}

int main(int argc, char **argv){
	

	//SIGNAL((int) SIGSEGV,interrupt_handler);
	SIGNAL((int) SIGINT,interrupt_handler);

	
	
	parse_cmd(argc,argv,&options);
	//print_options(&options);
	handle_data(&options,&graphe);
	
	affichage_graphique(&graphe);
	
	//free_dicos();
	free_Graphe(&graphe);
	free_Options(&options);
	return 0;
}