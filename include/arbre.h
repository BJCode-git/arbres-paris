#ifndef ARBRE_H
#define ARBRE_H
#define min(a,b) a < b ? a : b
#define max(a,b) a > b ? a : b

#include <math.h>

	#include "parse_cmd.h"
	#include "liste_mot.h"

extern liste_mot DICO_GENRE;
extern liste_mot DICO_LIBELLE;


typedef struct Arbre{
	int idbase;
	//char *typeemplacement;
	char *libellefrancais;
	char *genre;
	unsigned int circonferenceencm;
	unsigned char hauteurenm;
	Point position;
	
}Arbre;

float distance_euclidienne_au_carre(Point a, Point b);

void fprint_arbre(FILE *f, Arbre *a);

bool match_options(Arbre *a,Options *o);

void free_dicos();


#endif