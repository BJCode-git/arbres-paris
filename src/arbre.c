#include "../include/arbre.h"

liste_mot DICO_GENRE = {.next=NULL};
liste_mot DICO_LIBELLE = {.next=NULL};

void free_dicos(){
	free_liste(&DICO_GENRE);
	free_liste(&DICO_LIBELLE);
}

float distance_euclidienne_au_carre(Point a, Point b){
	return (b.x - a.x)*(b.x - a.x) + (b.y - a.y)*(b.y - a.y);
}

void fprint_arbre(FILE *f, Arbre *a){
	fprintf(f,"\t id : %i \n", a->idbase);
	fprintf(f,"\t libelle : %s \n", a->libellefrancais);
	fprintf(f,"\t genre : %s \n", a->genre);
	fprintf(f,"\t circonférence : %i (cm)\n", a->circonferenceencm);
	fprintf(f,"\t hauteur : %i (m)\n", a->hauteurenm);
	fprintf(f,"\t Position : ( %f ; %f ) \n", a->position.x, a->position.y);
}

bool match_options(Arbre *a,Options *o){

	if(a->hauteurenm>o->hauteur_limite )
		return false;

	if(a->genre !=NULL){
		if(strcmp(a->genre,o->genre)!=0)
			return false;
	}

	if(o->p_limite_1.x==0 &&  o->p_limite_1.y==0 && o->p_limite_2.x==0 && o->p_limite_2.y==0)
		return true;
	
	float x_max=max(o->p_limite_1.x,o->p_limite_2.x), x_min = min(o->p_limite_1.x,o->p_limite_2.x);
	float y_max=max(o->p_limite_1.y,o->p_limite_2.y), y_min = min(o->p_limite_1.y,o->p_limite_2.y);

	if( a->position.x > x_max || a->position.x < x_min || a->position.y > y_max || a->position.y < y_min ){
		return false;
	}

	return true;
}