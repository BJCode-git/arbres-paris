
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
 * 
 * - <CODE>make </CODE> : Génère le programme avec le nom "exe" ainsi que la documentation.
 * - <CODE>make all </CODE> : Génère le programme avec le nom "exe" ainsi que la documentation.
 * - <CODE>make exe </CODE> : Génère le programme avec le nom "exe".
 * - <CODE>make BIN="nom_programme" nom_programme </CODE> : Génère le programme avec le nom "nom_programme".
 * - <CODE>make docs </CODE> : Génère la documentation.
 * 
 * - <CODE>make clean_docs </CODE> : Supprime la documentation générée.
 * - <CODE>make clean </CODE> : Supprime les fichiers objet ainsi que le programme "exe".
 * - <CODE>make clean BIN="nom_programme" nom_programme  </CODE> : Supprime les fichiers objet ainsi que le programme "nom_programme".
 * - <CODE>make clean_data </CODE> : Supprime les données générées par le programme.
 * - <CODE>make clean_all </CODE> : Supprime la documentation, les données générées et le programme "exe".
 *
 * 
 * \subsection Utilisation du programme
 * 
 * - exemple minimal : <CODE> ./exe g -i arbres.csv  </CODE>
 * - actions : 
 *            * g (génère le fichier binaire) <br>
 *            * t (trouve l'arbre couvrant à partir du fichier binaire) <br>
 *            * b (génère le fichier binaire et trouve l'arbre couvrant) <br>
 * - fichier de données : -> -i FILE 
 * - sauver fichier binaire OUTPUT_FILE : -> -o OUTPUT_FILE 
 * - sauver arbre couvrant dans FILE : -> -t FILE 
 * - limiter distance des liens max à D_LIMITE : -> -l D_LIMITE 
 * - délimiter les arbres par X1,Y1,X2,Y2 : -> -f X1,Y1,X2,Y2 
 * - considérer seulement les arbres GENRE : -> -g GENRE 
 * - limiter hauteur à HAUTEUR : -> -h HAUTEUR 
 * - donner des statisques sur le graphe : -> -s 
 * - fenêtre d'affichage graphique : -> -w
 * 
 * \subsection Fonctionnement
 * On doit d'abord choisir l'action désirée : génère le fichier binaire des arbres à partir du .csv, trouver l'arbre couvrant à partir du fichier binaire, faire les deux successivement.
 * Le programme commence par parser les arguments et met à jour les options ou affiche le détail de erreurs de commande ainsi que l'aide.
 * Ensuite, on va gérér l'action à effectuer selon ce qui a été choisit.
 * Notons d'abord que dès que quelque chose ne va pas, le programme le notifie à l'utilisateur et s'interrompt.
 * Si l'on veut générer le fichier binaire, on parse le fichier csv lign par ligne, en prenant soin, de vérifier le bon format des lignes, sinon on notifie où s'arrête l'analyse du fichier et on arrête le programme.
 * Ces données sont directement sauver dans le fichier binaire à chaque fois que la ligne a fini d'être lu et l'arbre correspondant créé.
 * Si maintenant,l'on veut trouver l'arbre binaire, on procède de façon quasiment analogue en simplifiant la structure d'arbre récupéré depuis le fichier binaire, pour constuire le graphe avec les données utiles aux algorithmes seulement.
 * On prend soin de vérifier évidemment que l'arbre correspond aux contraintes.
 * Ensuite, si l'on doit trouver l'arbre couvrant, on le calcul avec Prim, en upposant que le Graphe est complet, ainsi on ne construit pas tous les n2 arcs, on ne construit au fil de l'algorithme seulement les n-1 qui vont permettre de former l'arbre couvrant.
 * Au passage, si l'option -l induit une restrictio sur l'ajout d'un arc, on détermine avec un premier indicateur si le graphe n'est pas Connexe. Cela permet de ne pas avoir à faire appel au test de connexité qu rajoute du temps de calcul en plus, quand on est assuré que tous les arcs ont bien pu être ajoutés.
 * Ensuite, avec une fonction, on vérifie si le graphe est finalement connexe ou non.
 * Si le graphe n'est pas connexe, on détermine ses composantes connexes et on garde la plus grande.
 * Il s'agit alors plus que de sauver les resultats (sous forme de fichier texte), dans le fichier correspondant et éventuellement de faire un affichage.
 * 
 *
 * \tableofcontents
 */
