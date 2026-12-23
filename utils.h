#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>
#include <stdio.h>

/* Resultats d'un chargement de fichier */
#define CHARGER_OK 0
#define CHARGER_ABSENT -1   /* aucun fichier / dossier */
#define CHARGER_CORROMPU -2 /* fichier illisible ou incoherent */

int lire_int(const char *msg, int *val);
int lire_char(const char *msg, char *val);
int lire_chaine(const char *msg, char *val, int taille);
int lire_case(int *ligne, int *colonne);
void init_console(void);
void afficher_message_compte_a_rebours(const char *msg, int duree);
void afficher_logo(const char *msg);

/* Prochaine ligne non vide. 0 = fin de fichier */
int ligne_suivante(FILE *f, char *buf, size_t taille);

/* Lisent la ligne "cle=valeur" suivante. 1 = ok, 0 = absente ou invalide */
int champ_texte(FILE *f, const char *cle, char *dest, size_t taille);
int champ_entier(FILE *f, const char *cle, int min, int max, int *val);

void quitter_jeu(void);

#endif