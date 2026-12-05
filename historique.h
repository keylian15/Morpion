/* historique.h */
#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include "partie.h"

/* Affiche la liste des parties sauvegardees (les plus recentes d'abord,
 * parties vides et fichiers illisibles exclus) et laisse l'utilisateur
 * en choisir une.
 * Retourne : 0 = partie choisie (copiee dans *selection),
 *           -1 = rien a choisir, saisie invalide ou retour au menu */
int select_partie(Partie *selection);

/* Revisualise une partie coup par coup (suivant / precedent / quitter).
 * "R" reprend la partie a l'etape affichee, dans une NOUVELLE sauvegarde :
 * la partie d'origine n'est jamais modifiee.
 * Retourne : 0 = ok, -1 = fin de l'entree */
int review_byStep(const Partie *p);

#endif
