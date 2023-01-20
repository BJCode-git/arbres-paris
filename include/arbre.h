/**
 * \file arbre.h
 * \brief Structure pour modéliser les arbres
 * \author Brelot Julien
 * 
 * Fichier qui définit l'objet arbre aisni que les fonctions associées 
 */

#ifndef ARBRE_H
#define ARBRE_H

#include "parse_cmd.h"
//#include "liste_mot.h"

/**
 * \struct Arbre
 * \brief Objet qui représente un arbre et toutes ses données.
 */
typedef struct Arbre{
	int idbase; /*<! id de l'arbre */
	
	char *libellefrancais;  /*!< libellé de l'arbre */
	char *genre;  /*!< genre de l'arbre */
	unsigned int circonferenceencm;  /*!< circonférence en cm de l'arbre */
	unsigned char hauteurenm; /*!< hauteur en m de l'arbre */
	Point position; /*!< position de l'arbre dans le système WGS 84*/
	
}Arbre;

/**
 * \fn void fprint_arbre(FILE *f, Arbre *a);
 * \brief Ecrit les informations d'un arbre.
 * Envoi les informations de l'arbre *a vers le flux *f.
 * La fonction n'ouvre ni ne ferme le flux *f.
 *
 * \param *f Pointeur vers un flux de fichier.
 * \param *a Pointeur vers un arbre.
 * \return void.
 */
void fprint_arbre(FILE *f, Arbre *a);

/**
 * \fn bool match_options(Arbre *a,Options *o)
 * \brief Indique si l'arbre correspond aux critères de sélection en option. 
 * 
 * \param *a Pointeur vers l'arbre.
 * \param *o Pointeur vers les options.
 * \return un booléen. Vrai si l'arbre correspond aux critères, faux sinon.
 */
bool match_options(Arbre *a,Options *o);

/**
 * \fn void initialiser_arbre(Arbre *a)
 * \brief Initialise par défaut les données d'un arbre
 * \param *a Pointeur vers l'arbre.
 * \return void
 */
void initialiser_arbre(Arbre *a);


#endif