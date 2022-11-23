#include "../include/parse_files.h"


// 0 si ok
// 1 si impossible d'ouvrir le fichier
// 2 si erreur rencontrée lors de la lecture


void safe_exit(int status){
	free_dicos();
	exit(status);
}

/*
typedef struct Arbre{
	int idbase;
	//char *typeemplacement;
	char *libellefrancais;
	char *genre;
	unsigned int circonferenceencm;
	unsigned char hauteurenm;
	Point position;
	
}Arbre;

*/

void save_arbre(FILE *f, Arbre *a){
	/*
	size_t taille= sizeof(int) + strlen(a->libellefrancais) + strlen(a->genre) +sizeof(unsigned int) + sizeof(unsigned char) + sizeof(Point);

	char *p=(char *)(&taille);
	for(size_t i=0;i<sizeof(size_t);i++){
		fputc(p[i],f);
	} */

	char *p=(char *)(&a->idbase);
	for(size_t i=0;i<sizeof(int);i++){
		fputc(p[i],f);
	}

	for(size_t i=0;a->libellefrancais[i]!='\0';i++){
		fputc(a->libellefrancais[i],f);
	}
	fputc('\0',f);

	for(size_t i=0;a->genre[i]!='\0';i++){
		fputc(a->genre[i],f);
	}
	fputc('\0',f);

	p=(char *)(&a->circonferenceencm);
	for(size_t i=0;i<sizeof(unsigned int);i++){
		fputc(p[i],f);
	}

	
	fputc(a->hauteurenm,f);

	p=(char *)(&a->position);
	for(size_t i=0;i<sizeof(Point);i++){
		fputc(p[i],f);
	}
	
}

int load_arbre(FILE *f, Arbre *a){
	
	size_t i=0;
	char temp[50];
	char c=fgetc(f);
	char *p=(char *)(&a->idbase);

	for(i=0;i<sizeof(int);i++){
		p[i]=fgetc(f);
	}
	
	if(feof(f))
		return 1;

	//lecture du libelle
	for(i=0;c!='\0' && i<50 && !feof(f);i++){
		temp[i]=0;
		c=fgetc(f);
	}
	temp[i]='\0';
	ajout_mot(&DICO_LIBELLE,temp);

	if(feof(f) || i==50)
		return 1;

	//lecture du genre
	c=fgetc(f);
	for(i=0;a->genre[i]!='\0' && i<50;i++){
		temp[i]=0;
		c=fgetc(f);
	}
	temp[i]='\0';
	ajout_mot(&DICO_GENRE,temp);

	if(feof(f) || i==50)
		return 1;

	p=(char *)(&a->circonferenceencm);
	for(i=0;i<sizeof(unsigned int) && !feof(f);i++){
		p[i]=fgetc(f);
	}

	if(feof(f))
		return 1;
	
	a->hauteurenm=(char) fgetc(f);

	if(feof(f))
		return 1;

	p=(char *)(&a->position);
	for(i=0;i<sizeof(Point) && !feof(f);i++){
		p[i]=fgetc(f);
	}
	
	if(i<sizeof(Point))
		return 1;

	return 0;

}

void handle_data(Options *o){
	if(o->action==trouve_poids_min)
		load_data(o);
	else
		parse_csv(o,300000);	
}

//IDBASE;TYPE EMPLACEMENT;DOMANIALITE;ARRONDISSEMENT;COMPLEMENT ADRESSE;NUMERO;LIEU / ADRESSE;IDEMPLACEMENT;LIBELLE FRANCAIS;GENRE;ESPECE;VARIETE OUCULTIVAR;CIRCONFERENCE (cm);HAUTEUR (m);STADE DE DEVELOPPEMENT;REMARQUABLE;geo_point_2d

void parse_csv(Options *o, int count_ligne){

	FILE *f = fopen(o->base_de_donnees,"r");
	if(f==NULL) safe_exit(1);
	
	char *filename=malloc(strlen(o->base_de_donnees)+11);//+".data"
	{
		int k=5;
		filename[0]='d';filename[1]='a';filename[2]='t';filename[3]='a';filename[4]='/';

		for(k=0;o->base_de_donnees[k]!='\0' && o->base_de_donnees[k]!='.';k++){
			filename[k+5]=o->base_de_donnees[k];
		}

		filename[k]='.';filename[k+1]='d';filename[k+2]='a';filename[k+3]='t';filename[k+4]='a';filename[k+5]='\0';
	}

	FILE *save_file =fopen(filename,"wb");
	if(save_file==NULL){
		fclose(f);
		safe_exit(1);
	}
	
	int error_occured=0;
	char ligne[350];
	char *words[17];

	fgets(ligne,350,f);// on lit la première ligne, on en fait rien, c'est juste l'organisation des données
	//fprintf(stdout,"  %s\n",ligne);

	int counter_l=0;
	int pas_ok_etape=0;

	while (!feof(f) && counter_l <= count_ligne)
	{
		counter_l++;
		fgets(ligne,350,f);
		//fprintf(stdout,"%s\n",ligne);
		split_string(words, ligne,';');
		

		Arbre a;//={}.;
		char *end= words[1];

        a.idbase = strtol( words[0], &end, 10 );
		if(end==words[0]){
			error_occured++;
			pas_ok_etape=1;
			break;
		}

		a.circonferenceencm = strtoul( words[12], &end, 10 );
		if(end==words[12]){
			error_occured++;
			pas_ok_etape=2;
			break;
		}

		a.hauteurenm = (unsigned char) strtoul( words[13], &end, 10 );
		if(end==words[13]){
			error_occured++;
			pas_ok_etape=3;
			break;
		}

		char *str_points[2];
		split_string(str_points,words[16],',');

		a.position.x = strtof( str_points[0], &end );
		if(end==str_points[0]){
			//printf("Pas un point : %s \n",str_points[0]);
			error_occured++;
			pas_ok_etape=4;
			break;
		}

		a.position.y = strtof( str_points[1], &end );
		if(end==str_points[1]){
			error_occured++;
			pas_ok_etape=5;
			break;
		}

		/*
		if( *words[8]=='\0' || *words[9]=='\0'){
			error_occured++;
			pas_ok_etape=6;
			break;
		}*/

		a.libellefrancais = ajout_mot(&DICO_LIBELLE,words[8]);

		a.genre = ajout_mot(&DICO_GENRE,words[9]);
		
		save_arbre(save_file,&a);
		//fprint_arbre(stdout,&a);
	}

	fclose(f);
	fclose(save_file);

	if(error_occured){
		fprintf(stderr,"Erreur lors de la lecture du fichier, l'intégrité a été compromise à l'étape : %i, à la ligne : %i \n", pas_ok_etape,counter_l);
		safe_exit(1);
	}
}




void load_data(Options *o){

	FILE *f = fopen(o->base_de_donnees,"rb");
	if(f==NULL){
		fprintf(stderr,"\n Impossible d'ouvrir le fichier ! \n");
		safe_exit(1);
	}

	printf("Lecture Arbres ...\n");
	int count=0;
	while (!feof(f))
	{
		Arbre a;
		load_arbre(f,&a);
		//printf("Arbre lu \n");
		count = count==50000 ? 0 :count+1;

		if(count==0)
			fprint_arbre(stdout,&a);
		
	}
	fclose(f);
}