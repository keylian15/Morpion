#ifndef GRILLE_H
#define GRILLE_H

#define TAILLE_GRILLE 3

extern char grille[TAILLE_GRILLE][TAILLE_GRILLE];

void initialiser_grille(void);
void afficher_grille(void);
void afficher_grille_sans_clear(void);

#endif
