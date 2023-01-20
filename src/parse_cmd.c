#include "../include/parse_cmd.h"

void afficher_erreur(char *format,...){
	va_list args;
  	va_start(args, format);

	fprintf(stderr,"\t\033[0;31m");
	vfprintf(stderr, format,args);
	fprintf(stderr,"\033[0m\n");
	va_end(args);
}

void afficher_avertissement(char *format,...){
	va_list args;
  	va_start(args, format);

	fprintf(stderr,"\t\033[0;33m");
	vfprintf(stderr, format,args);
	fprintf(stderr,"\033[0m\n");
	va_end(args);
}

void init_Options(Options *o){
	
	o->action=action_indefinie;
	o->n_limite = __INT_MAX__;
	
	o->base_de_donnees = NULL; 
	o->fichier_binaire_sauvegarde = NULL; // -o
	o->fichier_sauvegarde_resultats=NULL; // -t
	o->f=NULL; o->f2=NULL;
	o->dynamically_allocated=0x0;
	o->afficher_statistiques = false; // -s
	o->affichage_graphique = false;

	o->genre =NULL; // -g
	o->distance_limite=__FLT_MAX__;// -l
	o->hauteur_limite=255;//-h
	o->p_limite_1.x=0; o->p_limite_1.y=0;
	o->p_limite_2.x=0; o->p_limite_2.y=0;// -f
}

void print_options(Options *o){

	printf("action :  %i\n",o->action);
	printf("n limite arbres :  %i\n",o->n_limite);
	printf("base_de_donnees :  %s\n",o->base_de_donnees);
	printf("fichier_binaire_sauvegarde :  %s\n",o->fichier_binaire_sauvegarde);
	printf("fichier_sauvegarde_resultats :  %s\n",o->fichier_sauvegarde_resultats);
	printf("afficher_statistiques :  %i\n",o->afficher_statistiques);

	printf("genre :  %s\n",o->genre);
	printf("distance_limite :  %f\n",o->distance_limite);
	printf("hauteur_limite :  %i\n",o->hauteur_limite);
	printf("p_limite_1 : ( %f ; %f )\n",o->p_limite_1.x,o->p_limite_1.y);
	printf("p_limite_2 : ( %f ; %f )\n",o->p_limite_2.x,o->p_limite_2.y);
	
}

void print_help(void){

	printf("""\
	****** Utilisation du programme ****** \n\
	exemple minimal : ./exe g -i arbres.csv \n\
	action : -> g (génère le fichier binaire) \n\
	         -> t (trouve l'arbre couvrant à partir du fichier binaire) \n\
	         -> b (génère le fichier binaire et trouve l'arbre couvrant) \n\
	fichier de données : -> -i FILE \n\
	sauver fichier binaire OUTPUT_FILE : -> -o OUTPUT_FILE \n\
	sauver arbre couvrant dans FILE : -> -t FILE \n\
	limiter distance des liens max à D_LIMITE : -> -l D_LIMITE \n\
	limiter le nombre d'arbres à prendre en compte : -> -n N_LIMITE \n\
	délimiter les arbres par X1,Y1,X2,Y2 : -> -f X1,Y1,X2,Y2 \n\
	considérer seulement les arbres GENRE : -> -g GENRE \n\
	limiter hauteur à HAUTEUR : -> -h HAUTEUR \n\
	donner des statisques sur le graphe : -> -s \n\
	fenêtre d'affichage graphique : -> -w \n\
	afficher cette aide : --h ou --help\n""");

	exit(EXIT_SUCCESS);
}

// fonction qui va servir à découper une chaine en plusieurs (utilisée pour récupérer les points)
void split_string(char **tab, char *s, char c){
	int j=0;
	tab[0]=&s[0];
	
	for( int i=0; s[i]!='\0'; i++){
		if(s[i]==c){
			
			s[i] = '\0';
			j++;
			tab[j]=&s[i+1];
			
		}
	}
}

void parse_cmd(int argc, char **argv,Options *o){

	int option_index = 0;
	init_Options(o);

	static struct option long_options[] = 
	{
		{"h",no_argument, NULL, 0},
		{"help",no_argument, NULL, 0}
	};

	while (true){

		int c = getopt_long(argc, argv, "-i:n:o:t:g:l:wsh:f:", long_options, &option_index);
		if (c == -1)
			break;

		char * endPtr;
		switch (c){
			case 0:
				print_help();
			break;

			case 1: // g t b
				if(strlen(optarg)==1){
					switch (optarg[0]){
						case 'g':
							o->action = generer_fichier_binaire;
						break;
						case 't':
							o->action = trouve_poids_min;
						break;
						case 'b':
							o->action = genere_et_trouve;
						break;

						default:
							printf("Argument superflux '%s'\n", optarg);
					}
				}
				else
					printf("Argument superflux '%s'\n", optarg);
			break;

			case 'i': //read data file
				o->base_de_donnees = optarg;
			break;

			case 'n': //n arbres to consider
				//char * endPtr;
				int valuen = (int) strtol( optarg, &endPtr,10); 

				if ( endPtr == optarg ){
					printf("Un nombre entier était attendu par -n \n");
					print_help();
				}
				else if( valuen < 0){
					printf("Un nombre entier positif était attendu par -n \n");
					print_help();
				}

				o->n_limite = valuen;
			break;

			case 'o': //output file
				o->fichier_binaire_sauvegarde=optarg;
			break;

			case 't': // data result file
				o->fichier_sauvegarde_resultats=optarg;
			break;

			case 'g': // genre
				o->genre = optarg;
			break;

			case 'l': // distance max
				//char * endPtr;
				float valuel = strtof( optarg, &endPtr ); 

				if ( endPtr == optarg ){
					printf("Un nombre réél était attendu par -l \n");
					print_help();
				}
				else if(valuel<0){
					printf("Un nombre réél positif était attendu par -l \n");
					print_help();
				}
	
				o->distance_limite = valuel;
			break;

			case 's': // stats
				o->afficher_statistiques = true;
			break;

			case 'w': // fenêtre graphique
				o->affichage_graphique = true;
			break;

			case 'h': //hauteur
				//char * endPtr;
				unsigned char valueh = (unsigned char) strtol( optarg, &endPtr,10); 

				if ( endPtr == optarg ){
					printf("Un nombre réél était attendu par -h \n");
					print_help();
				}
	
				o->hauteur_limite = valueh;
			break;

			case 'f': // points limitants -f -f X1,Y1,X2,Y2

				char *str_points[2];
				split_string(str_points,optarg,',');

				Point p={.x=0,.y=0};
				for(int j =0;j<4; j++){
					
					//char * endPtr;
					float x = strtof( str_points[j], &endPtr ); 

					if ( endPtr == str_points[j] ) {
						printf("Un nombre réél était attendu par -f \n");
						print_help();
					} 
					
					if(j%2==0){
						p.x=x;
					}
					else{
						p.y=x;
						if(j==1)
							o->p_limite_1 = p;
						else 
							o->p_limite_2 = p;
					}

				}
			break;

			case '?':
				printf("Option \'%c\' inconnue \n", optopt);
				print_help();
			break;

			case ':':
				printf("L'option \'%c\' nécessite un argument ! \n", optopt);
				print_help();
			break;

			default:
				//printf("?? getopt returned character code 0%o ??\n", c);
				print_help();
		}
	}
	if(o->action==action_indefinie || o->base_de_donnees==NULL){
		print_help();
		afficher_erreur("\n Veuillez indiquer une action et un fichier à exploiter ! \n");
	}

	struct stat dir_data;
	if(stat("data",&dir_data)==-1 && errno!=0){
		mkdir("data",S_IRWXU | S_IRWXG | S_IXOTH);
	}
	errno=0;

	if(o->base_de_donnees!=NULL && o->fichier_binaire_sauvegarde==NULL && o->action!=trouve_poids_min){

		int taille = strlen(o->base_de_donnees);
		o->fichier_binaire_sauvegarde = (char *) calloc(taille+11,1);//+".data"

		if(o->fichier_binaire_sauvegarde!=NULL){
	
			strcat(o->fichier_binaire_sauvegarde,"data/");
			memccpy(o->fichier_binaire_sauvegarde+5,o->base_de_donnees,'.',taille);
			strcat(o->fichier_binaire_sauvegarde,"data");
		}
		else
			afficher_erreur("Impossible de générer dynamiquement un nom de fichier binaire, rééssayer en précisant un nom manuellement.");
		
		o->dynamically_allocated+=1;
	}

	
	if(o->base_de_donnees!=NULL && o->fichier_sauvegarde_resultats==NULL && o->action!=generer_fichier_binaire){

		if(o->action==trouve_poids_min){
			int taille = strlen(o->base_de_donnees);
			o->fichier_sauvegarde_resultats = (char *) calloc(taille+5,1);//+"res"
			memccpy(o->fichier_sauvegarde_resultats,o->base_de_donnees,'.',taille);
		}
		else{
			int taille = strlen(o->fichier_binaire_sauvegarde);
			o->fichier_sauvegarde_resultats = (char *) calloc(taille+5,1);//+"res"
			memccpy(o->fichier_sauvegarde_resultats,o->fichier_binaire_sauvegarde,'.',taille);
		
		}
		strcat(o->fichier_sauvegarde_resultats,"res");
		/*
		o->fichier_sauvegarde_resultats[k]='.';o->fichier_sauvegarde_resultats[k+1]='r';o->fichier_sauvegarde_resultats[k+2]='e';o->fichier_sauvegarde_resultats[k+3]='s';
		o->fichier_sauvegarde_resultats[k+4]='\0';
		*/

		o->dynamically_allocated+=2;
	}
	/*
	if(o->fichier_binaire_sauvegarde==NULL && o->action!=trouve_poids_min){
		time_t t = time(NULL);
    	struct tm *tm = localtime(&t);
		o->fichier_binaire_sauvegarde=malloc(100);
		strftime( o->fichier_binaire_sauvegarde, 100,"data/%d-%m-%Y_%H_%M_%S.data", tm );
	} */
}

void free_Options(Options *o){
	if(o==NULL)
		return;

	if(o->dynamically_allocated & 0x1)
		free(o->fichier_binaire_sauvegarde);
	if(o->dynamically_allocated & 0x2)
		free(o->fichier_sauvegarde_resultats);
}
