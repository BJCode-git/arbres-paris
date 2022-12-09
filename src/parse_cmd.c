#include "../include/parse_cmd.h"

void init_Options(Options *o){
	
	o->action=action_indefinie;
	o->n_limite = __INT_MAX__;
	
	o->base_de_donnees = NULL; 
	o->fichier_binaire_sauvegarde = NULL; // -o
	o->fichier_sauvegarde_resultats=NULL; // -t
	o->dynamically_allocated=0x0;
	o->afficher_statistiques = false; // -s

	o->genre =NULL; // -g
	o->distance_limite=-1;// -l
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
	délimiter les arbres par X1,Y1,X2,Y2 : -> -f X1,Y1,X2,Y2 \n\
	considérer seulement les arbres GENRE : -> -g GENRE \n\
	limiter hauteur à HAUTEUR : -> -h HAUTEUR \n\
	donner des statisques sur le graphe : -> -s \n""");
	/*
	'option -l LIMITE permettra d'interdire de relier des arbres si leur distance est supérieur à LIMITE
(dans ce cas le graphe de sortie n'est pas forcément couvrant, vous devez alors récupérer la plus
grande composante connexe qu'il est possible de relier par de telles cordes).
l'option -s donnera des statistiques sur le graphe (diamètre, degré moyen, ...). Cette option est
surtout utile avec l'option -l
l'option -f X1,Y1,X2,Y2 pourrait permettre de ne prendre en compte que les arbres situé dans une
zone géographique délimité part les points X1,Y1 et X2,Y2.
l'option -g GENRE permettra de ne prendre en compte que les arbres du genre donnée.
l'option -h HAUTEUR p
	*/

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

/* 	ancienne version de split string
void split_string(char **tab, char *s, char c){
	int j=1;
	tab[0]=&s[0];
	
	for( int i=0; s[i]!='\0'; i++){
		if(s[i]==c){
			tab[j]=&s[i+1];
			s[i] = '\0';
			i++;
			j++;
		}
	}
}
*/

void parse_cmd(int argc, char **argv,Options *o){

	int option_index = 0;
	init_Options(o);

	static struct option long_options[] = 
	{
		{"h",no_argument, NULL, 0},
		{"help",no_argument, NULL, 0}
	};

	while (true){

		int c = getopt_long(argc, argv, "-i:n:o:t:g:l:sh:f:", long_options, &option_index);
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
				float valuel = strtod( optarg, &endPtr ); 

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
					float x = strtod( str_points[j], &endPtr ); 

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
		fprintf(stderr,"Veuillez indiquer une action et un fichier à exploiter ! \n");
		print_help();
	}

	if(o->base_de_donnees!=NULL && o->fichier_binaire_sauvegarde==NULL && o->action!=trouve_poids_min){

		o->fichier_binaire_sauvegarde=malloc(strlen(o->base_de_donnees)+11);//+".data"
		int k=5;
		o->fichier_binaire_sauvegarde[0]='d';o->fichier_binaire_sauvegarde[1]='a';o->fichier_binaire_sauvegarde[2]='t';o->fichier_binaire_sauvegarde[3]='a';o->fichier_binaire_sauvegarde[4]='/';

		for(k=0;o->base_de_donnees[k]!='\0' && o->base_de_donnees[k]!='.';k++){
			o->fichier_binaire_sauvegarde[k+5]=o->base_de_donnees[k];
		}

		o->fichier_binaire_sauvegarde[k+5]='.';o->fichier_binaire_sauvegarde[k+6]='d';o->fichier_binaire_sauvegarde[k+7]='a';o->fichier_binaire_sauvegarde[k+8]='t';o->fichier_binaire_sauvegarde[k+9]='a';o->fichier_binaire_sauvegarde[k+10]='\0';
		o->dynamically_allocated+=1;
	}

	
	if(o->base_de_donnees!=NULL && o->fichier_sauvegarde_resultats==NULL && o->action!=generer_fichier_binaire){
		int k=0;
		if(o->action==trouve_poids_min){
			o->fichier_sauvegarde_resultats=malloc(strlen(o->base_de_donnees)+5);//+".data"
			for(;o->base_de_donnees[k]!='\0' && o->base_de_donnees[k]!='.';k++){
				o->fichier_sauvegarde_resultats[k] =  o->base_de_donnees[k];
			}
		}
		else{
			o->fichier_sauvegarde_resultats=malloc(strlen(o->fichier_binaire_sauvegarde)+5);//+".data"
			for(;o->fichier_binaire_sauvegarde[k]!='\0' && o->fichier_binaire_sauvegarde[k]!='.';k++){
				o->fichier_sauvegarde_resultats[k] = o->fichier_binaire_sauvegarde[k];
			}
		}

		o->fichier_sauvegarde_resultats[k]='.';o->fichier_sauvegarde_resultats[k+1]='r';o->fichier_sauvegarde_resultats[k+2]='e';o->fichier_sauvegarde_resultats[k+3]='s';
		o->fichier_sauvegarde_resultats[k+4]='\0';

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

/* Structure qui servait à définir les arguments attendu lorsque je parsais

typedef enum{
	rien =0,
	nom_fichier_donnees,
	nom_fichier,
	genre,
	options,
	entier,
	reel,
	points, 
	repetition_action, 
	action_non_definie,
	ouverture_impossible

}Argument_attendu;

*/

/* Fonction qui servait à afficher les erreurs lorsque je parsais 
// fonction qui sert à indiquer l'erreur rencontrée (s'il y a lieu),
// lorsque l'on parse les commandes et quitte le programme avec une erreur

void erreur_argument_attendu(char *arg_i,Argument_attendu expected){
	//fprintf(stderr,"Erreur argument \n");
	fprintf(stderr,"Erreur argument %s inattendu, ",arg_i);
	switch (expected){
		case nom_fichier:
			fprintf(stderr,"attendu : nom de fichier");
			break;
		case genre:
			fprintf(stderr,"attendu : nom de genre");
			break;
		case reel:
			fprintf(stderr,"attendu : reel");
			break;
		case entier:
			fprintf(stderr,"attendu : entier");
			break;
		case options:
			fprintf(stderr,"attendu : h,-h, l, s,f,g help ou f (--h pour l'utilisation)");
			break;
		case points:
			printf("attendu : 4 flottants séparés par une virgule");
			break;
		case repetition_action:
			printf("action répétée");
			break;
		case ouverture_impossible:
			printf("ouverture du fichier impossible");
		default:

		break;
	
	}
	fprintf(stderr,"\n");
	exit(EXIT_FAILURE);
}
*/

/* Ancienne fonction pour parser les arguments
void parse_cmd(int argc, char **argv,Options *o){
	if(argc==1)
		return print_help();

	init_Options(o);
	argc--;
	for(int i=1; i<=argc;i++){
		//int j=0;
		Argument_attendu expect=rien;
		char *arg= argv[i];

		if(expect==rien){
			Actions defaut=action_indefinie;
			switch(arg[0]){
				case 'g':
					defaut=generer_fichier_binaire;
				case 't':
					defaut= defaut == action_indefinie ? trouve_poids_min : defaut;
				case 'b':

					defaut= defaut == action_indefinie ? genere_et_trouve : defaut;
					expect = nom_fichier_donnees;
					o->action = defaut;

					if(i<argc) i++;
					else erreur_argument_attendu(argv[i],nom_fichier);

					//o->fichier_sauvegarde_resultats = argv[i];

					break;
				case '-':
					expect = options;
					///i--;
					break;
				default: 
					erreur_argument_attendu(argv[i],expect);
			}
			//i++;
		}

		if(expect==nom_fichier_donnees && i<argc){

			if(strcmp(argv[i],"-i")==0 ){
				
				if(o->base_de_donnees != NULL)
					erreur_argument_attendu(argv[i],repetition_action);

				if(i<argc) i++;
				else break;
				
				o->base_de_donnees = argv[i];

				if(o->base_de_donnees[0]=='-')
					erreur_argument_attendu(argv[i],nom_fichier_donnees);
					
				if(i<argc && strcmp(argv[i],"-t")==0 &&!fopen(o->base_de_donnees,"rb"))
					erreur_argument_attendu(argv[i],ouverture_impossible);

				expect = rien;
			}
			else
				erreur_argument_attendu(argv[i],expect);

		}

		else if(expect==options){
			if(strcmp(argv[i],"-help")==0 || strcmp(argv[i],"--h")==0)
				print_help();
			printf(" \t lecture options : %s, argc = %i, i= %i\n", argv[i],argc,i);

			char * endPtr;

			switch(argv[i][1]){
				case 't':

					if(i<argc) i++;
					else erreur_argument_attendu(argv[i],nom_fichier);

					if(argv[i][0]=='-')
						erreur_argument_attendu(argv[i],nom_fichier);

					o->fichier_sauvegarde_resultats = argv[i];
					
					expect=rien;

				break;

				case 's':
					
					o->afficher_statistiques = true;
					expect=rien;

				break;

				case 'g':

					if(i<argc) i++;
					else erreur_argument_attendu(argv[i],genre);

					o->genre= argv[i];
					expect=rien;

				break;

				case 'l':

					if(i<argc) i++;
					else erreur_argument_attendu(argv[i],reel);

					//char * endPtr;
					float value = strtod( argv[i], &endPtr ); 

					if ( endPtr == argv[i] ) 
						erreur_argument_attendu(argv[i],expect);
					

					o->distance_limite = value;
					expect=rien;

				break;

				case 'h':

					if(i<argc) i++;
					else erreur_argument_attendu(argv[i],entier);

					//char * endPtr;
					unsigned char val = (unsigned char) strtol( argv[i], &endPtr, 10 ); 

					if ( endPtr == argv[i] ) 
						erreur_argument_attendu(argv[i],expect);
					

					o->hauteur_limite = val;
					expect=rien;

				break;

				case 'f':

					if(i<argc) i++;
					else erreur_argument_attendu(argv[i],reel);

					char *str_points[2];
					split_string(str_points,argv[i],',');

					Point p={.x=0,.y=0};
					for(int j =0;j<4; j++){
						
						//char * endPtr;
						float x = strtod( str_points[j], &endPtr ); 

						if ( endPtr == str_points[j] ) {
							erreur_argument_attendu(str_points[j],expect);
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

					expect=rien;

				break; 

				default:
					erreur_argument_attendu(argv[i],options);
				break;
			}

		}

	}

	print_options(o);

	if(o->action==action_indefinie || o->base_de_donnees ==NULL){
		fprintf(stderr,"Action non définie ou fichier de données non fournit \n");
		fprintf(stderr,"Action : %i, Fichier : %s",o->action, o->base_de_donnees);
		exit(EXIT_FAILURE);
	}
}
*/