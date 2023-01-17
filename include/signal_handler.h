/**
 * \file signal_handler.h
 * \brief Gestion des signaux 
 * \author Brelot Julien
 * 
 * Permet de gérer l'interruption SIGINT.
 */

#ifndef SIGNAL_HANDLER_H
#define SIGNAL_HANDLER_H
#include <signal.h>
#include <unistd.h>
#include <string.h>
//#define  _POSIX_C_SOURCE  199309L

/**
 * \var SIGNAL_BLOCKED
 * \brief Indique le numéro du signal bloqué.
 * Cette variable sert en cas d'interruption. Elle est globale pour que les fonctions d'interruption puissent y accéder et la modifier.
*/
//extern /*volatile*/ int SIGNAL_BLOCKED;

/**
 * \var DEFAULT_HANDLER
 * \brief Contient le gestionnaire d'interruption par défaut 
 * Cette variable sert en cas d'interruption. Elle est globale pour que les fonctions d'interruption puissent y accéder et la modifier.
*/
//extern struct sigaction DEFAULT_HANDLER;

/** \fn ignore_temporairement_signal(int signum)
 * \brief Permet suspendre le traitement d'une interruption et de l'ignorer.
 * \param signum numéro du signal
 * \return void
*/
void ignore_temporairement_signal(int signum);

/** \fn is_signal_blocked(int signum)
 * \brief Détermine si un signal a été bloqué et ignoré.
 * \param signum numéro du signal
 * \return
*/
int is_signal_blocked(int signum);

/** \fn set_default_handler(struct sigaction *sighandler);
 * \brief Définit le gestionnaire d'interruption par défaut
 * \param *sighandler Pointeur vers un objet sigaction
 * \return void
*/
void set_default_handler(struct sigaction *sighandler);

/** \fn
 * \brief Rétablit la gestion d'interruption du signal avec le gestionnaire par défaut
 * \param signum numéro du signal
*/
void reset_signal_flag(int signum);

#endif