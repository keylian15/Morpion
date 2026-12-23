#ifndef GRILLE_H
#define GRILLE_H
#include "personnalisation.h"
#define TAILLE_GRILLE 3

extern char grille[TAILLE_GRILLE][TAILLE_GRILLE];

void initialiser_grille(void);
void afficher_grille(const Personnalisation *perso);
void afficher_grille_sans_clear(const Personnalisation *perso);

#endif
