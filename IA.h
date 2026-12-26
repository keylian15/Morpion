#ifndef IA_H
#define IA_H

#include "personnalisation.h"

/**
 * @brief Fait jouer l'IA au niveau facile.
 *
 * Choisit une case vide au hasard, place @p symbole sur cette case et
 * retourne les coordonnées de la case jouée.
 *
 * @param symbole Symbole utilisé par l'IA.
 * @param ligne Adresse recevant la ligne jouée, comprise entre 1 et
 *              TAILLE_GRILLE.
 * @param colonne Adresse recevant la colonne jouée, comprise entre 1 et
 *                TAILLE_GRILLE.
 */
void jouer_ia_facile(char symbole, int *ligne, int *colonne);

/**
 * @brief Fait jouer l'IA au niveau moyen.
 *
 * Tente d'abord de gagner au coup suivant, puis bloque une victoire immédiate
 * du joueur. Si aucun de ces coups n'est possible, elle choisit une case vide
 * au hasard.
 *
 * @param symbole Symbole utilisé par l'IA.
 * @param ligne Adresse recevant la ligne jouée, comprise entre 1 et
 *              TAILLE_GRILLE.
 * @param colonne Adresse recevant la colonne jouée, comprise entre 1 et
 *                TAILLE_GRILLE.
 * @param perso Personnalisation utilisée pour déterminer les symboles des
 *              deux joueurs.
 */
void jouer_ia_moyenne(char symbole, int *ligne, int *colonne,
                      Personnalisation *perso);
void jouer_ia_difficile(char symbole);
void jouer_ia_expert(char symbole);
#endif