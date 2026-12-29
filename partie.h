/* partie.h */
#ifndef PARTIE_H
#define PARTIE_H

#include "personnalisation.h"
typedef struct {
  int joueur;  /* 1 ou 2 */
  int ligne;   /* 1 a 3 */
  int colonne; /* 1 a 3 */
} Coup;

typedef struct {
  int etat; /* 3 = en cours, 0 = nul, 1/2 = gagnant */
  int nb_coups;
  char id[32];  /* "AAAAMMJJ_HHMMSS", sert aussi de nom de fichier */
  char mode[8]; /* "2j" / "ordi" / "ia_mid" / "ia_dif" / "ia_exp" */
  Coup coups[9];

  Personnalisation personnalisation;
} Partie;

/* Initialise une nouvelle partie et cree son fichier de sauvegarde.
 * Retourne : 0 = ok, -1 = erreur (id impossible, dossier ou fichier non cree)
 */
int initialiser_partie(Partie *p, const char *mode,
                       const Personnalisation *perso);
void relancer_partie(Partie *p);

#endif