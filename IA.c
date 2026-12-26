#include "IA.h"
#include "grille.h"
#include "victoire.h"
#include <stdlib.h>
#include <string.h>

/**
 * @brief Recherche les cases libres de la grille.
 *
 * Parcourt les lignes et les colonnes du tableau dans l'ordre croissant.
 * Chaque case libre est stockée sous la forme d'un indice aplati :
 * ligne * TAILLE_GRILLE + colonne.
 *
 * Les coordonnées internes sont donc en base zéro. Elles doivent être
 * converties en coordonnées affichées en ajoutant 1 à la ligne et à la
 * colonne avant de les retourner au reste du jeu.
 *
 * @param plateau Grille sur laquelle rechercher les cases libres.
 * @param cases_vides Tableau recevant les indices aplatis des cases libres.
 * @return Nombre de cases libres trouvées, de 0 à
 *         TAILLE_GRILLE * TAILLE_GRILLE.
 */
static int trouver_cases_vides(char plateau[TAILLE_GRILLE][TAILLE_GRILLE],
                               int cases_vides[TAILLE_GRILLE *
                                               TAILLE_GRILLE]) {
  int nombre_cases_vides = 0;

  for (int ligne = 0; ligne < TAILLE_GRILLE; ligne++) {
    for (int colonne = 0; colonne < TAILLE_GRILLE; colonne++) {
      if (plateau[ligne][colonne] == ' ')
        cases_vides[nombre_cases_vides++] =
            ligne * TAILLE_GRILLE + colonne;
    }
  }

  return nombre_cases_vides;
}

void jouer_ia_facile(char symbole, int *ligne, int *colonne) {
  int cases_vides[TAILLE_GRILLE * TAILLE_GRILLE];
  *ligne = 0;
  *colonne = 0;

  int nombre_cases_vides = trouver_cases_vides(grille, cases_vides);

  if (nombre_cases_vides == 0)
    return;
  // Choisir une case vide aléatoire
  int choix = rand() % nombre_cases_vides;
  // Convertir l'index choisi en coordonnées de ligne et de colonne
  int index = cases_vides[choix];
  int ligne_case = index / TAILLE_GRILLE;
  int colonne_case = index % TAILLE_GRILLE;
  grille[ligne_case][colonne_case] = symbole;
  *ligne = ligne_case + 1;
  *colonne = colonne_case + 1;
}

/**
 * @brief Teste si @p symbole gagne sur une case vide.
 *
 * On passe nb_coups = 9 volontairement à verifier_reussite : ça évite
 * qu'elle renvoie 3 (partie en cours). Elle renvoie alors 'tour' s'il y a
 * un alignement, 0 sinon. Ne pas "corriger" ce 9 en nb_coups réel.
 * 'tour' doit être le numéro du joueur qui possède 'symbole'
 * (1 = humain, 2 = IA), car verifier_reussite renvoie 'tour' et non
 * le symbole gagnant.
 *
 * Une copie locale de la grille est utilisée pour chaque recherche. Le symbole
 * est placé temporairement sur une case puis retiré juste après l'évaluation.
 * Cette restauration garantit que chaque case suivante est testée à partir de
 * l'état initial réel de la partie et qu'aucun coup simulé ne reste dans la
 * grille globale.
 *
 * @param symbole Symbole à simuler sur une case vide.
 * @param tour Joueur représenté par @p symbole : 1 pour le joueur humain ou
 *             2 pour l'IA.
 * @param ligne Adresse recevant la ligne gagnante, en coordonnées affichées.
 * @param colonne Adresse recevant la colonne gagnante, en coordonnées
 *                affichées.
 * @return 1 si un coup gagnant est trouvé, 0 sinon.
 */
static int trouver_coup(char symbole, int tour, int *ligne, int *colonne) {
  int cases_vides[TAILLE_GRILLE * TAILLE_GRILLE];
  char simulation[TAILLE_GRILLE][TAILLE_GRILLE];
  memcpy(simulation, grille, sizeof simulation);
  int nombre_cases_vides =
      trouver_cases_vides(simulation, cases_vides);

  for (int i = 0; i < nombre_cases_vides; i++) {
    int ligne_case = cases_vides[i] / TAILLE_GRILLE;
    int colonne_case = cases_vides[i] % TAILLE_GRILLE;
    simulation[ligne_case][colonne_case] = symbole;
    // On passe volontairement nb_coups = 9 pour forcer verifier_reussite à
    // renvoyer 0 ou tour, pas partie en cours (3)
    int resultat =
        verifier_reussite(simulation, tour, TAILLE_GRILLE * TAILLE_GRILLE);
    simulation[ligne_case][colonne_case] = ' ';

    if (resultat == tour) {
      *ligne = ligne_case + 1;
      *colonne = colonne_case + 1;
      return 1;
    }
  }
  return 0;
}

void jouer_ia_moyenne(char symbole, int *ligne, int *colonne,
                      Personnalisation *perso) {
  char symbole_joueur = (symbole == perso->joueurs[0].caractere)
                            ? perso->joueurs[1].caractere
                            : perso->joueurs[0].caractere;
  *ligne = 0;
  *colonne = 0;

  /* 1. Niveau moyen : environ 45 % des tours sont purement aléatoires. */
  if (rand() % 100 < 45) {
    jouer_ia_facile(symbole, ligne, colonne);
    return;
  }

  /* 2. Sinon, joue immédiatement si une case vide permet la victoire. */
  if (trouver_coup(symbole, 2, ligne, colonne)) {
    grille[*ligne - 1][*colonne - 1] = symbole;
    return;
  }

  /* 3. À défaut de victoire immédiate, bloque celle du joueur. */
  if (trouver_coup(symbole_joueur, 1, ligne, colonne)) {
    grille[*ligne - 1][*colonne - 1] = symbole;
    return;
  }

  /* 4. Enfin, si aucune priorité tactique ne s'applique, joue au hasard. */
  jouer_ia_facile(symbole, ligne, colonne);
}

void jouer_ia_difficile(char symbole) {
  // Implémentation de l'IA difficile
}

void jouer_ia_expert(char symbole) {
  // Implémentation de l'IA expert
}