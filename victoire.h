#ifndef VICTOIRE_H
#define VICTOIRE_H
#include "partie.h"

int verifier_reussite(const char board[3][3], int tour, int nb_coups);
void afficher_resultat(const Partie *partie);

#endif // VICTOIRE_H