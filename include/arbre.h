#ifndef ARBRE_H
#define ARBRE_H
#define min(a,b) a < b ? a : b
#define max(a,b) a > b ? a : b
#define DEMI_GRAND_AXE 6378137.0
#define APLATISSEMENT 1/(298.257223563) 
#define DEMI_PETIT_AXE 6356752.314245179497563967
#define PREMIERE_EXCENTRICITE 0.081819190842622


#include <math.h>	
#include "parse_cmd.h"
#include "liste_mot.h"


//extern Graphe GRAPHE_ARBRES;


typedef struct Arbre{
	int idbase;
	
	char *libellefrancais;
	char *genre;
	unsigned int circonferenceencm;
	unsigned char hauteurenm;
	Point position;
	
}Arbre;


void fprint_arbre(FILE *f, Arbre *a);
bool match_options(Arbre *a,Options *o);






#endif