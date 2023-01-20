/* Standard library */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

 
/* Personnal headers */

	#include "../include/parse_cmd.h"
	#include "../include/parse_files.h"
	#include "../include/SDL.h"


void construit_echantillons_graphes(Graphe *G1,Graphe *G2,Graphe *G3){

}




void interrupt_handler(int signum){
	Options options; 
	Graphe G;
	init_Options(&options);
	initiate_Graphe(&G,10,10);
	clean_exit_on_sig(0,&options,&G);
	printf("Quittons le programme.");
};

void test_options(int argc, char **argv){
	Options o;
	parse_cmd(argc,argv,&o);
	print_options(&o);
	free_Options(&o);
}

void test_sigaction(){
	

	struct sigaction action;
	sigemptyset(&action.sa_mask); 
	action.sa_flags = 0;
	action.sa_handler = &interrupt_handler;
	set_default_handler(&action);

	clock_t t1,t2;
	size_t s=0;
	do{
		t2 = clock();
		if(t2 - t1 > CLOCKS_PER_SEC){
			s++;
			printf("Attente de Ctrl+C depuis %lu secondes \n", s);
			t1 = t2;
		}
	}while(1);
	

}

void test_sigaction2(){
	

	struct sigaction action;
	sigemptyset(&action.sa_mask); 
	action.sa_flags = 0;
	action.sa_handler = &interrupt_handler;
	set_default_handler(&action);

	ignore_temporairement_signal(SIGINT);

	clock_t t1,t2;
	size_t s=0;
	do{
		t2 = clock();
		if(t2 - t1 > CLOCKS_PER_SEC){
			s++;
			printf("Attente de Ctrl+C depuis %lu secondes", s);
			t1 = t2;
		}

		if(is_signal_blocked(SIGINT)){
			reset_signal_flag(SIGINT);
			break;
		}

	}while(1);
	
	printf("Fin de l'attente");

}

void print_help_test(){
	printf("""\
		1 : test les options après le premier nombre entré \
		2 : test l'interruption avec le handler \
		3 : test l'ignorance et la reprise d'interruption \
		""");
}

int main(int argc, char **argv){

	int choix_test = 0;
	char *test_ptr;
	choix_test = strtol(argv[1],&test_ptr,10);

	if(choix_test==0L && test_ptr==argv[1])
		print_help_test();
	

	switch(choix_test){

		case 1:
			test_options(argc-1, argv+1);
		break;

		case 2:
			test_sigaction();
		break;

		case 3:
			test_sigaction2();
		break;

		case 4:

		break;

		case 5:

		break;

		case 6:

		break;

		case 7:

		break;

		case 8:

		break;

		case 9:

		break;

		case 10:

		break;

		default:
			print_help_test();
	}

	return 0;
}

/*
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
	print_options(&options);

	handle_data(&options,&graphe);
	
	if( (options.action==trouve_poids_min || options.action == genere_et_trouve) && options.affichage_graphique){
		MainWindowConstructor(&w);
		affichage_graphique(&w,&graphe);
		quitter_affichage(&w);

	}
	
	
	free_Graphe(&graphe);
	free_Options(&options);
	
	return 0;
}
*/
