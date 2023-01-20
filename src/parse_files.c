#include "../include/parse_files.h"
#define FREAD(restrict_ptr,size,n,restrict_stream) \
	if(fread(restrict_ptr ,size , n , restrict_stream)==0 && errno!=0){ \
		perror("Erreur lors de la lecture du fichier avec fread"); \
		errno = 0; \
	}

#define FGETS(restrict_char,n,__restrict_stream) \
	if( fgets(restrict_char, n,__restrict_stream) && errno!=0 ){ \
		perror("Erreur lors de la lecture du fichier avec fgets"); \
		errno = 0;\
	}


void safe_exit(int status,Options *o,Graphe *G){
	if(o->f!=NULL)
		fclose(o->f);
	if(o->f2!=NULL)
		fclose(o->f2);

	/*
	if(o->action != trouve_poids_min)
		remove(o->fichier_binaire_sauvegarde);
	*/

	free_Graphe(G);
	free_Options(o);

	exit(status);
}

void clean_exit_on_sig(int signum, Options *o,Graphe *G){
	
	/** 
	 * Permet de rétablir l'affichage par défaut dans la console si jamais 
	 * une interruption survient lors des algorithmes où une barre de progression est affichée.
	*/
	printf("\033[0;0m");
	
	afficher_avertissement("Interruption programme : %s",strsignal(signum));
	afficher_avertissement("Arbre couvrant := nombre d'arbres traités : %lu | indice dernier arbre traité : %lu",nb_arbres_traites, indice_arbre_traite);
	
	safe_exit(1,o,G);
}

void handle_data(Options *o,Graphe *G){
	
	switch (o->action){

		case genere_et_trouve:

		case generer_fichier_binaire :
			printf("\nParse csv ...");
			parse_csv(o);
			printf(" -> ok \n");
			if(o->action==generer_fichier_binaire)
				break;
			////free_dicos();

		case trouve_poids_min :
			if( o->n_limite != __INT_MAX__ )
				initiate_Graphe(G,o->n_limite,o->n_limite-1);
			else
				initiate_Graphe(G,0,0);
				
			printf("Initialisation Graphe -> ok\n");

			load_data(o,G);
			shrink_to_fit_sommets(G);
			if(o->n_limite == __INT_MAX__)
				realloc_Arcs(G,G->n_sommets);


			printf("Chargement des données -> ok\n");

			printf("Recherche arbre couvrant ...\n");
			//arbre_couvrant(G);
			int connexe = -1;
			connexe = arbre_couvrant_heavy_memory(G,o->distance_limite);
			printf("Arbre couvrant-> ok\n");

			
			if(connexe==-1){
				afficher_erreur("Problème lors du calcul de l'arbre couvrant");
				clean_exit_on_sig(SIGINT,o,G);
			}
			else{
				
				if(o->afficher_statistiques){
					shrink_to_fit_arcs(G);
					save_stats(o,G);
				}

				if (connexe) printf("G est connnexe \n");
				else{
					if(est_connexe(G)) printf("G est connexe \n");
					else{
						printf("G n'est pas connexe \n");
						o->afficher_statistiques = true;
						// petite technique pour que dans save result on n'écrase pas le fichier existant
						// car extrait_plus_grande_composante_connexe  va écrire dedans.
						extrait_plus_grande_composante_connexe(G,o);
					}
				}
			}
			
			save_result(o,G);

		break;

		default:
			clean_exit_on_sig(SIGINT,o,G);
		break;

	}	
}

void save_arbre(FILE *f, Arbre *a){
	
	char zero='\0';

	fwrite(&(a->idbase),sizeof(a->idbase),1,f);

	for(size_t i=0;a->libellefrancais[i]!='\0';i++){
		fwrite(&(a->libellefrancais[i]),sizeof(char),1,f);
	}
	fwrite(&zero,1,sizeof(char),f);

	for(size_t i=0;a->genre[i]!='\0';i++){
		fwrite(&(a->genre[i]),sizeof(char),1,f);
	}
	fwrite(&zero,sizeof(char),1,f);

	fwrite(&(a->circonferenceencm),1,sizeof(a->circonferenceencm),f);
	
	fwrite(&(a->hauteurenm),sizeof(a->hauteurenm),1,f);
	fwrite(&(a->position),sizeof(a->position),1,f);

}

//IDBASE;TYPE EMPLACEMENT;DOMANIALITE;ARRONDISSEMENT;COMPLEMENT ADRESSE;NUMERO;LIEU / ADRESSE;IDEMPLACEMENT;LIBELLE FRANCAIS;GENRE;ESPECE;VARIETE OUCULTIVAR;CIRCONFERENCE (cm);HAUTEUR (m);STADE DE DEVELOPPEMENT;REMARQUABLE;geo_point_2d

void parse_csv(Options *o){

	//FILE *f = fopen(o->base_de_donnees,"r");
	o->f = fopen(o->base_de_donnees,"r");
	if(o->f==NULL) safe_exit(1,o,NULL);
	
	//FILE *save_file = fopen(o->fichier_binaire_sauvegarde,"wb");
	o->f2 = fopen(o->fichier_binaire_sauvegarde,"wb");
	if(o->f2==NULL){
		fclose(o->f);
		o->f = NULL;
		safe_exit(1,o,NULL);
	}
	
	int error_occured=0;
	char ligne[350];
	char *words[17];

	FGETS(ligne,349,o->f);// on lit la première ligne, on en fait rien, c'est juste l'organisation des données

	int counter_l=0;
	int pas_ok_etape=0;

	ignore_temporairement_signal(SIGINT);

	while (!feof(o->f) && counter_l <= o->n_limite && !is_signal_blocked(SIGINT))
	{
		counter_l++;
		FGETS(ligne,349,o->f);
		split_string(words, ligne,';');
		

		Arbre *a = (Arbre *) malloc(sizeof(Arbre));//={}.;
		initialiser_arbre(a);
		char *end= words[1];

        a->idbase = strtol( words[0], &end, 10 );
		if(end==words[0]){
			error_occured++;
			pas_ok_etape=1;
			break;
		}

		a->circonferenceencm = strtoul( words[12], &end, 10 );
		if(end==words[12]){
			error_occured++;
			pas_ok_etape=2;
			break;
		}

		a->hauteurenm = (unsigned char) strtoul( words[13], &end, 10 );
		if(end==words[13]){
			error_occured++;
			pas_ok_etape=3;
			break;
		}

		char *str_points[2];
		split_string(str_points,words[16],',');

		a->position.x = strtod( str_points[0], &end );
		if(end==str_points[0]){
			error_occured++;
			pas_ok_etape=4;
			break;
		}

		a->position.y = strtod( str_points[1], &end );
		if(end==str_points[1]){
			error_occured++;
			pas_ok_etape=5;
			break;
		}

		//a->libellefrancais = ajout_mot(&DICO_LIBELLE,words[8]);
		a->libellefrancais = (char *)  malloc(strlen(words[8])+1);
		strcpy(a->libellefrancais,words[8]);

		//a->genre = ajout_mot(&DICO_GENRE,words[9]);
		a->genre = (char *) malloc(strlen(words[9])+1);
		strcpy(a->genre,words[9]);

		//if(counter_l%50000==0)
			//fprint_arbre(stdout,a);
			//fprintf(stdout,"\n");

		//Si l'arbre correspond bien aux contraintes définies ( 0 contrainte par défaut)
		if(match_options(a,o))
			save_arbre(o->f2,a);
		free(a->libellefrancais);
		free(a->genre);
		free(a);
		//fprint_arbre(stdout,&a);
	}

	fclose(o->f);
	o->f = NULL;
	fclose(o->f2);
	o->f2 = NULL;
	//fprintf(stdout,"Memory = %lu \n",memory);

	if(error_occured){
		afficher_erreur("Erreur lors de la lecture du fichier, l'intégrité a été compromise à l'étape : %i, à la ligne : %i \n", pas_ok_etape,counter_l);
		safe_exit(1,o,NULL);
	}

	//free_dicos();

	if(is_signal_blocked(SIGINT))
		safe_exit(1,o,NULL);
	
	reset_signal_flag(SIGINT);

}

/**
 * \fn int load_arbre_bis(FILE *f, Arbre *a)
 * \brief Afficher les options de ligne de commande du programme.
 * \param f Pointeur vers le flux de fichier à lire
 * \param a Pointeur vers un arbre dans lequel charger les données
 * \return 0 si l'arbre est lu, 2 si on a lu un arbre et est arrivé à la fin du fichier,
 *  -1 s'il y a un problème
 */
#define limite_char 60
int load_arbre_bis(FILE *f, Arbre *a){
	
	size_t i=0;
	char temp[limite_char+1]="\0";
	char c='\0';

	FREAD( &(a->idbase),sizeof(a->idbase),1,f)
	
	if(feof(f)) return -1;

	//lecture du libelle
	FREAD( &c,1,sizeof(char),f)
	for(i=0;c!='\0' && i<limite_char && !feof(f);i++){
		temp[i]=c;
		FREAD( &c,sizeof(char),1,f)
	}
	temp[i]='\0';

	//a->libellefrancais = ajout_mot(&DICO_LIBELLE,temp);
	a->libellefrancais = (char *) malloc(strlen(temp)+1);
	strcpy(a->libellefrancais, temp);

	if(feof(f) || i==limite_char){
		free(a->genre);
		free(a->libellefrancais);
		return -1;
	}

	//lecture du genre
	FREAD( &c,1,sizeof(char),f)
	for(i=0;c!='\0' && i<limite_char;i++){
		temp[i]=c;
		FREAD( &c,sizeof(char),1,f)
	}
	temp[i]='\0';

	//a->genre = ajout_mot(&DICO_GENRE,temp);
	a->genre = (char *) malloc(strlen(temp)+1);
	strcpy(a->genre,temp);

	if(feof(f) || i==limite_char){
		free(a->genre);
		free(a->libellefrancais);
		return -1;
	}

	// Lecture circonferenceencm
	
	FREAD( &(a->circonferenceencm),sizeof(a->circonferenceencm),1,f)

	if(feof(f)) {
		free(a->genre);
		free(a->libellefrancais);
		return -1;
	}
	
	// Lecture hauteur
	FREAD( &(a->hauteurenm),sizeof(a->hauteurenm),1,f)

	if(feof(f)) {
		free(a->genre);
		free(a->libellefrancais);
		return -1;
	}
	
	// Lecture position
	FREAD( &(a->position),sizeof(a->position),1,f)

	if(feof(f))	return 2;

	return 0;

}


void load_data(Options *o, Graphe *G){


	//FILE *f=NULL;
	if(o->action==trouve_poids_min)
		o->f = fopen(o->base_de_donnees,"rb");
	else
		o->f = fopen(o->fichier_binaire_sauvegarde,"rb");
	if(o->f==NULL){
		afficher_erreur("Impossible d'ouvrir le fichier !");
		safe_exit(1,o,G);
	}

	//printf("Lecture Arbres ...\n");
	int ret=0;
	int count=0;
	int unmatched=0;
	
	ignore_temporairement_signal(SIGINT);
	while (!feof(o->f) && ret!=2 && count<o->n_limite && !is_signal_blocked(SIGINT) )
	{
		count++;

		Arbre *a = (Arbre *) malloc(sizeof(Arbre));
		initialiser_arbre(a);
		ret=load_arbre_bis(o->f,a);
		//printf("Arbre lu \n");
		if(ret==-1){
			free(a);
			afficher_erreur("Le fichier ne semble pas correspondre au bon format, il n'a pas été possible de lire correctement les données ");
			safe_exit(1,o,G);
			//break;
		}
		//fprint_arbre(stdout,a);
		
		if(match_options(a,o)){
			//printf("\t match -> ajout ... \n");
			if(ajout_Arbre_Graphe(G,a)==NULL) afficher_avertissement("Problème lors de l'ajout d'un arbre");
			
		}
		else{
			unmatched++;
		}

		free(a->genre);
		free(a->libellefrancais);
		free(a);
	}
	if(unmatched)
		printf("\t -> %i arbres insatisfont les contraintes en options \n", unmatched);
	//print_Graphe(G);

	//free_dicos();
	fclose(o->f);
	o->f = NULL;

	if(is_signal_blocked(SIGINT))
		safe_exit(1,o,G);
	
	reset_signal_flag(SIGINT);

}

void save_result(Options *o,Graphe *G){
	if(o->afficher_statistiques)
		o->f = fopen(o->fichier_sauvegarde_resultats,"a");
	else
		o->f = fopen(o->fichier_sauvegarde_resultats,"w");
	if(o->f==NULL){
		afficher_erreur("Impossible d'ouvrir le fichier !");
		safe_exit(1,o,G);
	}

	fprint_Graphe(o->f,G);
	fclose(o->f);
	o->f = NULL;

}

void save_stats(Options *o,Graphe *G){

	o->f = fopen(o->fichier_sauvegarde_resultats,"w");
	if(o->f==NULL){
		
		afficher_avertissement("Impossible d'ouvrir le fichier %s !",o->fichier_sauvegarde_resultats);
		return;

	}

	float deg=0.0,d=0.0;
	deg = degre_moyen(G);
	d = diametre(G);
	fprintf(o->f,"\n***** Statistiques *****\n"\
	"\t Degré moyen : %f \n"\
	"\t Diamètre : %f \n" \
	"\t Ordre du graphe : %lu \n" \
	"*************************\n"
	,deg,d,G->n_sommets);

	fclose(o->f);
	o->f = NULL;
}
