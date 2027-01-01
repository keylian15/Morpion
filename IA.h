#ifndef IA_H
#define IA_H

#include "grille.h"

/**
 * @brief Fait jouer l'IA au niveau facile.
 *
 * Choisit une case vide au hasard, place @p symbole sur cette case et
 * retourne les coordonnées de la case jouée.
 *
 * @param symbole Symbole utilisé par l'IA.
 * @param ligne Adresse recevant la ligne jouée, comprise entre 1 et
 *              TAILLE_GRILLE. Vaut 0 si aucune case vide n'est disponible.
 * @param colonne Adresse recevant la colonne jouée, comprise entre 1 et
 *                TAILLE_GRILLE. Vaut 0 si aucune case vide n'est disponible.
 *
 * @warning Les pointeurs @p ligne et @p colonne doivent être non NULL.
 * @warning Aucun coup n'est joué si la grille ne contient plus de case vide.
 */
void jouer_ia_facile(char symbole, int *ligne, int *colonne);

/**
 * @brief Fait jouer l'IA au niveau moyen.
 *
 * L'IA applique les priorités suivantes :
 * - joue au hasard dans environ 45 % des cas ;
 * - sinon, joue un coup gagnant immédiat ;
 * - sinon, bloque un coup gagnant immédiat du joueur ;
 * - sinon, choisit une case vide au hasard.
 *
 * @param symbole Symbole utilisé par l'IA.
 * @param ligne Adresse recevant la ligne jouée, comprise entre 1 et
 *              TAILLE_GRILLE. Vaut 0 si aucun coup n'est joué.
 * @param colonne Adresse recevant la colonne jouée, comprise entre 1 et
 *                TAILLE_GRILLE. Vaut 0 si aucun coup n'est joué.
 * @param perso Personnalisation utilisée pour déterminer les symboles des
 *              deux joueurs.
 *
 * @warning Les pointeurs @p ligne, @p colonne et @p perso doivent être non
 *          NULL.
 * @warning Si la grille est pleine, aucun coup n'est joué et les coordonnées
 *          sont mises à 0.
 * @warning Dans environ 45 % des cas, cette fonction joue immédiatement au
 *          hasard comme le niveau facile.
 */
void jouer_ia_moyenne(char symbole, int *ligne, int *colonne,
                      Personnalisation *perso);

/**
 * @brief Calcule le résultat optimal d'une grille par minimax.
 *
 * Explore récursivement les coups des deux joueurs jusqu'à la fin de la
 * partie. L'IA maximise le score et l'adversaire le minimise. Une victoire
 * vaut 10 moins la profondeur, une défaite vaut la profondeur moins 10, et un
 * nul vaut 0. La profondeur compte les coups simulés depuis le plateau fourni.
 * Le plateau fourni est restauré après les simulations.
 *
 * @param plateau Grille à analyser.
 * @param symbole_ia Symbole dont le score est maximisé.
 * @param symbole_joueur Symbole de l'adversaire, qui minimise le score.
 * @param prochain_symbole Symbole du joueur qui doit jouer ensuite.
 * @return Score positif si l'IA peut forcer une victoire, 0 si le meilleur
 *         résultat est un nul, score négatif si l'adversaire peut forcer une
 *         victoire.
 * @warning Les symboles doivent être différents et distincts de l'espace ;
 *          @p prochain_symbole doit être l'un d'eux.
 */
int calculer_score_minimax(char plateau[TAILLE_GRILLE][TAILLE_GRILLE],
                           char symbole_ia, char symbole_joueur,
                           char prochain_symbole);

/**
 * @brief Fait jouer l'IA au niveau difficile.
 *
 * Évalue les coups légaux avec Minimax. Dans environ 90 % des cas, choisit
 * aléatoirement parmi les coups au meilleur score ; dans les 10 % restants,
 * choisit parmi les autres coups légaux pour laisser une chance au joueur.
 * S'il n'existe aucun coup moins bon, choisit tout de même un meilleur coup.
 *
 * @param symbole Symbole utilisé par l'IA.
 * @param ligne Adresse recevant la ligne jouée, en coordonnées de 1 à
 *              TAILLE_GRILLE. Vaut 0 si aucun coup n'est joué.
 * @param colonne Adresse recevant la colonne jouée, en coordonnées de 1 à
 *                TAILLE_GRILLE. Vaut 0 si aucun coup n'est joué.
 * @warning Les pointeurs @p ligne et @p colonne doivent être non NULL.
 */
void jouer_ia_difficile(char symbole, int *ligne, int *colonne);

/**
 * @brief Fait jouer l'IA au niveau expert.
 *
 * Évalue chaque coup légal avec Minimax complet et joue un coup au score
 * maximal, sans introduire de choix aléatoire. Comme le morpion est un jeu
 * résolu, un adversaire qui joue lui aussi parfaitement peut empêcher toute
 * victoire : la partie se termine alors par un match nul. Si l'adversaire
 * commet une erreur, Minimax permet à l'IA de choisir un coup gagnant.
 *
 * Le symbole de l'adversaire est déduit de la grille ; il doit donc déjà s'y
 * trouver.
 *
 * @param symbole Symbole utilisé par l'IA.
 * @param ligne Adresse recevant la ligne jouée, en coordonnées de 1 à
 *              TAILLE_GRILLE.
 * @param colonne Adresse recevant la colonne jouée, en coordonnées de 1 à
 *                TAILLE_GRILLE.
 */
void jouer_ia_expert(char symbole, int *ligne, int *colonne);
#endif
