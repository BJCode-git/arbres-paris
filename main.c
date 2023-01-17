
/* Standard library */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

 
/* Personnal headers */

	#include "include/parse_cmd.h"
	#include "include/parse_files.h"
	#include "include/SDL.h"

static Options options;
static Graphe graphe;
static MainWindow w;

void interrupt_handler(int signum){
	clean_exit_on_sig(signum,&options,&graphe);
	quitter_affichage(&w);
}


int main(int argc, char **argv){

	// mise en place du gestionnaire d'interruption par défaut
	struct sigaction action;
	sigemptyset(&action.sa_mask); 
	action.sa_flags = 0;
	action.sa_handler = &interrupt_handler;
	set_default_handler(&action);

	
	parse_cmd(argc,argv,&options);
	handle_data(&options,&graphe);
	
	if(options.action==trouve_poids_min || options.action == genere_et_trouve){
		MainWindowConstructor(&w);
		affichage_graphique(&w,&graphe);
		quitter_affichage(&w);

	}
	
	
	free_Graphe(&graphe);
	free_Options(&options);
	
	return 0;
}


/*! \mainpage Arbre couvrant minimum 
 *
 * \section presentation_sec Présentation du programme
 *
 * This is the Plegat documentation.
 * 
 * \section requis_sec Outils requis 
 * - <a href="https://wiki.libsdl.org/SDL2/Installation"> SDL2 </a>
 * 	 <CODE>sudo apt-get install libsdl2-dev</CODE>
 * - <a href="https://www.doxygen.nl/index.html"> Doxygen </a>
 * 	<CODE>sudo apt install doxygen-doc doxygen </CODE>
 *
 * \section compilation_sec Options de compilations et make
 *ziuegfeziu 
 *
 
 *
 * 
 * \subsection running Running the program	
 * In a command window, etc etc...
 *
 * \tableofcontents
 */

//\tableofcontents