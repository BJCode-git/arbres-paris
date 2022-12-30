
/* Standard library */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>


/* #define SIGACTION(signum, handler){\
	struct sigaction action; \
	sigemptyset(&action.sa_mask); \
	action.sa_flags = 0; \
	action.sa_handler = handler; \
  if(sigaction( signum, &action,NULL) == SIG_ERR) {\
    perror("Tentative de récupération de l'erreur échouée \n");\
    exit(2);\
  }\
}  */
 
/* Personnal headers */

	#include "include/parse_cmd.h"
	#include "include/parse_files.h"
	#include "include/SDL.h"

Options options;
Graphe graphe;
MainWindow w;

void interrupt_handler(int signum){
	clean_exit_on_sig(signum,&options,&graphe);
	quitter_affichage(&w);
}


int main(int argc, char **argv){
	struct sigaction action;
	//bzero(&action, sizeof(action));
	sigemptyset(&action.sa_mask); 
	action.sa_flags = 0;
	action.sa_handler = &interrupt_handler;
	
	set_default_handler(&action);
	//sigaction((int) SIGINT, &action,NULL);

	
	parse_cmd(argc,argv,&options);
	//print_options(&options);
	handle_data(&options,&graphe);
	
	if(options.action==trouve_poids_min || options.action == genere_et_trouve){
		MainWindowConstructor(&w);
		affichage_graphique(&w,&graphe);
		quitter_affichage(&w);

	}
	
	
	//free_dicos();
	free_Graphe(&graphe);
	free_Options(&options);
	return 0;
}