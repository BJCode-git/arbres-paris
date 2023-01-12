/**
 * \file liste_mot.h
 * \brief Structure de liste de mot ordonnée
 * \author Brelot Julien
 * 
 * Fichier désuet
 */

#ifndef LISTE_MOT_H
#define LISTE_MOT_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct element_liste{
	char *mot;
	struct element_liste *next;
}element_liste;

typedef struct liste_mot{
	element_liste *next;
}liste_mot;

char* ajout_mot(liste_mot *l, char *string);
void free_liste(liste_mot *l);void printliste(liste_mot *l);

extern liste_mot DICO_GENRE;
extern liste_mot DICO_LIBELLE;
void free_dicos();

#endif