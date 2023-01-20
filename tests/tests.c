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
	initiate_Graphe(G1,5,4);
	initiate_Graphe(G2,5,4);
	initiate_Graphe(G3,5,4);

	Arbre_Algos a[6];
	a[0].position.x=0;a[0].position.y=0;
	a[1].position.x=1;a[1].position.y=0;
	a[2].position.x=1;a[2].position.y=1;
	a[3].position.x=2;a[3].position.y=0;
	a[4].position.x=2;a[4].position.y=1;
	a[5].position.x=2;a[5].position.y=2;

	for(int i = 0; i<5;i++){
		a[i].idbase =i;
	}

	//ajout des sommets aux graphes

	for(int i = 0; i<5;i++){
		ajout_Arbre_algos_Graphe(G1,&a[i]);
	}
	for(int i = 0; i<5;i++){
		ajout_Arbre_algos_Graphe(G2,&a[i]);
	}
	for(int i = 0; i<5;i++){
		ajout_Arbre_algos_Graphe(G3,&a[i]);
	}

	// on contruit G1 pou qu'il ne soit pas connexe
	G1->A[0].g = 0; G1->A[0].d = 1;

	// on construit G2 pour qu'il soit connexe
	for(int i = 0; i<5;i++){
		G2->A[i].g=i;
		G2->A[i].d=i+1;
	}

	// on construit G3 pour qu'il est une plus grande composante connexe à 4 sommets et une autre à 2 sommets
	G3->A[0].g = 0; G3->A[0].d = 1;
	G3->A[1].g = 1; G3->A[1].d = 2;
	G3->A[2].g = 2; G3->A[2].d = 3;

	G3->A[1].g = 4; G3->A[1].d = 5;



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



void test_connexite(){
	Graphe G1,G2,G3;

	construit_echantillons_graphes(&G1,&G2,&G3);

	if(est_connexe(&G1))
		printf("G1 est connexe \n");
	else
		printf("G1 n'est pas connexe \n");

	if(est_connexe(&G2))
		printf("G2 est connexe \n");
	else
		printf("G2 n'est pas connexe \n");

	if(est_connexe(&G3))
		printf("G3 est connexe \n");
	else
		printf("G3 n'est pas connexe \n");

	Options o;
	init_Options(&o);
	o.afficher_statistiques = true;
	o.fichier_sauvegarde_resultats = "test-4/resultats.txt";

	
	extrait_plus_grande_composante_connexe(&G1,&o);
	extrait_plus_grande_composante_connexe(&G2,&o);
	extrait_plus_grande_composante_connexe(&G3,&o);

}

void test_arbre_couvrant(){
	Graphe G1,G2,G3;
	construit_echantillons_graphes(&G1,&G2,&G3);


	Options o;
	init_Options(&o);
	o.afficher_statistiques = true;
	o.fichier_sauvegarde_resultats = "test-5/resultats.txt";

	arbre_couvrant_heavy_memory(&G1,o.distance_limite);
	arbre_couvrant_heavy_memory(&G2,o.distance_limite);
	arbre_couvrant_heavy_memory(&G3,o.distance_limite);

	save_result(&o,&G1);
	save_result(&o,&G2);
	save_result(&o,&G3);
}

void print_help_test(){
	printf("""\
		1 : test les options après le premier nombre entré \
		2 : test l'interruption avec le handler \
		3 : test l'ignorance et la reprise d'interruption \
		4 :test_connexite \
		5 : test_arbre_couvrant \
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
			test_connexite();
		break;

		case 5:
			test_arbre_couvrant();
		break;

		case 6:

		break;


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
