/**
 * \file parse_cmd.h
 * \brief Prise en charge des options en ligne de commande
 * \author Brelot Julien
 * 
 * Fichier qui permet de parser les arguments, définir les options, et quelques structures associées. 
 */

#ifndef PARSE_CMD_H
#define PARSE_CMD_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <getopt.h>
#include <stdarg.h>
#include <errno.h>
#include <sys/stat.h>
//#include <time.h> 

#define min(a,b) a < b ? a : b
#define max(a,b) a > b ? a : b

/**
 * \enum bool
 * \brief Définit un type booléen
 */
typedef enum bool{
	false = 0,
	true =1
}bool;

/**
 * \enum bool
 * \brief Définit un type Action 
 * Ce type permet de définir les actions que le programme devra effectuer
 */
typedef enum Actions{
	action_indefinie, /*!< Aucune action définié */
	generer_fichier_binaire,  /*!< Générer un fichier binaire  -g */
	trouve_poids_min, /*!< Trouver l'arbre de poids minimal à partir des données stockées dans un fichier binaire -t */
	genere_et_trouve /*!< Génére le fichier binaire et trouve l'abre de poids minimal. -b */
} Actions;


/**
 * \struct Point
 * \brief Objet qui représentant un point à 2 coordonnées
 */
typedef struct Point{
	float x;
	float y;
}Point;

/**
 * \struct Options
 * \brief Objet qui permet de stocker les options et autres paramètres du programme
 */
typedef struct Options{

	Actions action; /*!< Action à effectuer*/
	int n_limite; /*!< Nombre limite d'arbre à considérer -n*/
	
	char *base_de_donnees; /*!< Nom du fichier de données qui contient les arbres -i */
	char *fichier_binaire_sauvegarde; /*!< Nom du fichier binaire à créer ou charger-o */
	char *fichier_sauvegarde_resultats; /*!< Nom du fichier binaire à créer ou charger-t */
	char dynamically_allocated; /*!< Variable qui prmet de savoir si les les noms précédents ont été alloués et générés par le programme. */ // 
	FILE *f,*f2; /*!< Variable qui permet de pointer sur un descripteur de fichier ouvert */
	bool afficher_statistiques; /*!< Booléen pour savoir si l'on doit calculer et afficher des statistiques sur le graphe  -s*/
	bool affichage_graphique; /*!< Booléen pour savoir si l'on doit gfaire un affichage graphique du graphe -s*/

	char *genre; /*!< Définit le genre que doivent avoir les arbres  -g*/
	float distance_limite;/*!< Définit la distance maximum d'un arc reliant deux arbres -l*/
	unsigned char hauteur_limite;/*!< Définit la hauteur maximum d'un arbre (en m) -h*/ 
	Point p_limite_1,p_limite_2;/*!< Définit en encadrement de la positon d'un arbre -f*/ 
}Options;

/**
 * \fn void init_Options(Options *o)
 * \brief Initialise les options avec des valeurs par défaut
 *
 * \param *o Pointeur vers les options.
 * \return void.
 */
void init_Options(Options *o);

/**
 * \fn void print_options(Options *o)
 * \brief Afficher les options vers la sortie standard (stdout)
 *
 * \param *o Pointeur vers les options.
 * \return void.
 */
void print_options(Options *o);

/**
 * \fn split_string(char **tab, char *s, char c)
 * \brief Découpe une chaine de caractère selon un délimitateur
 * Découpe s et stocke chaque mot découpé dans le tableau tab. Le délimatateur est donné par le caractère c.
 * Attention, i faut que tab dispose de suffisament d'espace pour pouvoir ajouter chaque mot. De plus s est modifié.
 * \param **tab Tableau  de char *. 
 * \param *s chaine de caractère à découper.
 * \param c Caractère délimitateur.
 * \return void.
 */
void split_string(char **tab, char *s, char c);

/**
 * \fn void print_help(void)
 * \brief Afficher les options de ligne de commande du programme.
 * \return void.
 */
void print_help(void); //--h ou -help

/**
 * \fn parse_cmd(int argc, char **argv,Options *o)
 * \brief Parse les arguments en ligne de commande et sauvegarde les options.
 * \param argc nombre d'arguments
 * \param **argv arguments
 * \param *o Options
 * \return void.
 */
void parse_cmd(int argc, char **argv,Options *o);

/**
 * \fn void free_Options(Options *o)
 * \brief Libère les potentielles ressources utilisées pour les options o.
 * \param *o Pointeur vers les options.
 * \return void.
 */
void free_Options(Options *o);

/*
* \fn void afficher_erreur(char *format,...)
 * \brief Affiche une erreur sur stderr
 * \param *format,... Format et message à afficher
 * \return void.
*/
void afficher_erreur(char *format,...);

/*
* \fn void afficher_erreur(char *format,...)
 * \brief Affiche un avertissement sur stderr
 * \param *format,... Format et message à afficher
 * \return void.
*/
void afficher_avertissement(char *format,...);

#endif