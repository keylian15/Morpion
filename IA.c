#include "IA.h"
#include "grille.h"
#include <stdlib.h>
#include <string.h>

/**
 * @brief États retournés lors de l'évaluation d'une grille simulée.
 *
 * Les valeurs entières vont de 0 à 3 et identifient ces états ; elles ne
 * représentent pas des scores Minimax.
 */
typedef enum {
  ETAT_DEFAITE = 0,         /**< L'adversaire a aligné ses symboles. */
  ETAT_MATCH_NUL = 1,       /**< La grille est pleine sans alignement gagnant. */
  ETAT_PARTIE_EN_COURS = 2, /**< Il reste des cases et aucun joueur n'a gagné. */
  ETAT_VICTOIRE = 3         /**< Le symbole évalué a aligné ses symboles. */
} EtatGrille;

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

static int a_aligne(char plateau[TAILLE_GRILLE][TAILLE_GRILLE],
                    char symbole) {
  for (int i = 0; i < TAILLE_GRILLE; i++) {
    if ((plateau[i][0] == symbole && plateau[i][1] == symbole &&
         plateau[i][2] == symbole) ||
        (plateau[0][i] == symbole && plateau[1][i] == symbole &&
         plateau[2][i] == symbole))
      return 1;
  }

  return (plateau[0][0] == symbole && plateau[1][1] == symbole &&
          plateau[2][2] == symbole) ||
         (plateau[0][2] == symbole && plateau[1][1] == symbole &&
          plateau[2][0] == symbole);
}

/**
 * @brief Évalue l'état d'une grille par rapport au symbole donné.
 *
 * @param plateau Grille simulée à évaluer.
 * @param symbole Symbole dont on cherche à déterminer l'issue.
 * @return L'un des états ETAT_DEFAITE, ETAT_MATCH_NUL,
 *         ETAT_PARTIE_EN_COURS ou ETAT_VICTOIRE.
 */
static EtatGrille evaluer_grille(char plateau[TAILLE_GRILLE][TAILLE_GRILLE],
                                 char symbole) {
  if (a_aligne(plateau, symbole))
    return ETAT_VICTOIRE;

  for (int ligne = 0; ligne < TAILLE_GRILLE; ligne++) {
    for (int colonne = 0; colonne < TAILLE_GRILLE; colonne++) {
      char autre_symbole = plateau[ligne][colonne];
      if (autre_symbole != ' ' && autre_symbole != symbole &&
          a_aligne(plateau, autre_symbole))
        return ETAT_DEFAITE;
    }
  }

  int cases_vides[TAILLE_GRILLE * TAILLE_GRILLE];
  if (trouver_cases_vides(plateau, cases_vides) == 0)
    return ETAT_MATCH_NUL;

  return ETAT_PARTIE_EN_COURS;
}

/**
 * @brief Explore les coups suivants et attribue un score à leur issue.
 *
 * @param profondeur Nombre de coups simulés depuis le plateau de départ.
 *                   Elle commence à 0 et augmente après chaque coup joué.
 */
static int minimax_recursif(char plateau[TAILLE_GRILLE][TAILLE_GRILLE],
                            char symbole_ia, char symbole_joueur,
                            char prochain_symbole, int profondeur) {
  EtatGrille etat = evaluer_grille(plateau, symbole_ia);
  /*
   * La profondeur départage les issues identiques : gagner tôt augmente le
   * score, tandis que perdre tard le rapproche de zéro.
   */
  if (etat == ETAT_VICTOIRE)
    return 10 - profondeur;
  if (etat == ETAT_DEFAITE)
    return profondeur - 10;
  if (etat == ETAT_MATCH_NUL)
    return 0;

  int cases_vides[TAILLE_GRILLE * TAILLE_GRILLE];
  int nombre_cases_vides = trouver_cases_vides(plateau, cases_vides);
  /* L'IA choisit le score maximal ; l'adversaire cherche le minimal. */
  int maximiser = prochain_symbole == symbole_ia;
  int meilleur_score;
  if (maximiser)
    meilleur_score = -11;
  else
    meilleur_score = 11;

  for (int i = 0; i < nombre_cases_vides; i++) {
    int ligne = cases_vides[i] / TAILLE_GRILLE;
    int colonne = cases_vides[i] % TAILLE_GRILLE;
    plateau[ligne][colonne] = prochain_symbole;

    /* Explore le coup suivant, puis annule la simulation avant le prochain. */
    char symbole_suivant;
    if (maximiser)
      symbole_suivant = symbole_joueur;
    else
      symbole_suivant = symbole_ia;
    /* Le coup simulé ajoute un niveau à la profondeur de recherche. */
    int score = minimax_recursif(plateau, symbole_ia, symbole_joueur,
                                 symbole_suivant, profondeur + 1);
    plateau[ligne][colonne] = ' ';

    if ((maximiser && score > meilleur_score) ||
        (!maximiser && score < meilleur_score))
      meilleur_score = score;
  }

  return meilleur_score;
}

int calculer_score_minimax(char plateau[TAILLE_GRILLE][TAILLE_GRILLE],
                           char symbole_ia, char symbole_joueur,
                           char prochain_symbole) {
  /* Le plateau fourni est la racine de l'arbre de recherche : profondeur 0. */
  return minimax_recursif(plateau, symbole_ia, symbole_joueur,
                          prochain_symbole, 0);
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
 * Une copie locale de la grille est utilisée pour chaque recherche. Le symbole
 * est placé temporairement sur une case puis retiré juste après l'évaluation.
 * Cette restauration garantit que chaque case suivante est testée à partir de
 * l'état initial réel de la partie et qu'aucun coup simulé ne reste dans la
 * grille globale.
 *
 * @param symbole Symbole à simuler sur une case vide.
 * @param ligne Adresse recevant la ligne gagnante, en coordonnées affichées.
 * @param colonne Adresse recevant la colonne gagnante, en coordonnées
 *                affichées.
 * @return 1 si un coup gagnant est trouvé, 0 sinon.
 */
static int trouver_coup(char symbole, int *ligne, int *colonne) {
  int cases_vides[TAILLE_GRILLE * TAILLE_GRILLE];
  char simulation[TAILLE_GRILLE][TAILLE_GRILLE];
  memcpy(simulation, grille, sizeof simulation);
  int nombre_cases_vides =
      trouver_cases_vides(simulation, cases_vides);

  for (int i = 0; i < nombre_cases_vides; i++) {
    int ligne_case = cases_vides[i] / TAILLE_GRILLE;
    int colonne_case = cases_vides[i] % TAILLE_GRILLE;
    simulation[ligne_case][colonne_case] = symbole;
    EtatGrille resultat = evaluer_grille(simulation, symbole);
    simulation[ligne_case][colonne_case] = ' ';

    if (resultat == ETAT_VICTOIRE) {
      *ligne = ligne_case + 1;
      *colonne = colonne_case + 1;
      return 1;
    }
  }
  return 0;
}

void jouer_ia_moyenne(char symbole, int *ligne, int *colonne,
                      Personnalisation *perso) {
  char symbole_joueur;
  if (symbole == perso->joueurs[0].caractere)
    symbole_joueur = perso->joueurs[1].caractere;
  else
    symbole_joueur = perso->joueurs[0].caractere;
  *ligne = 0;
  *colonne = 0;

  /* 1. Niveau moyen : environ 45 % des tours sont purement aléatoires. */
  if (rand() % 100 < 45) {
    jouer_ia_facile(symbole, ligne, colonne);
    return;
  }

  /* 2. Sinon, joue immédiatement si une case vide permet la victoire. */
  if (trouver_coup(symbole, ligne, colonne)) {
    grille[*ligne - 1][*colonne - 1] = symbole;
    return;
  }

  /* 3. À défaut de victoire immédiate, bloque celle du joueur. */
  if (trouver_coup(symbole_joueur, ligne, colonne)) {
    grille[*ligne - 1][*colonne - 1] = symbole;
    return;
  }

  /* 4. Enfin, si aucune priorité tactique ne s'applique, joue au hasard. */
  jouer_ia_facile(symbole, ligne, colonne);
}

static int evaluer_coups_legaux(char symbole, char *symbole_joueur,
                                int cases_vides[], int scores[]) {
  *symbole_joueur = '\0';
  for (int ligne = 0; ligne < TAILLE_GRILLE; ligne++) {
    for (int colonne = 0; colonne < TAILLE_GRILLE; colonne++) {
      char symbole_case = grille[ligne][colonne];
      if (symbole_case != ' ' && symbole_case != symbole) {
        *symbole_joueur = symbole_case;
        break;
      }
    }
    if (*symbole_joueur != '\0')
      break;
  }

  if (*symbole_joueur == '\0')
    return 0;

  int nombre_cases_vides = trouver_cases_vides(grille, cases_vides);
  for (int i = 0; i < nombre_cases_vides; i++) {
    int ligne_case = cases_vides[i] / TAILLE_GRILLE;
    int colonne_case = cases_vides[i] % TAILLE_GRILLE;
    char simulation[TAILLE_GRILLE][TAILLE_GRILLE];
    memcpy(simulation, grille, sizeof simulation);
    simulation[ligne_case][colonne_case] = symbole;
    scores[i] = calculer_score_minimax(simulation, symbole, *symbole_joueur,
                                      *symbole_joueur);
  }

  return nombre_cases_vides;
}

void jouer_ia_difficile(char symbole, int *ligne, int *colonne) {
  *ligne = 0;
  *colonne = 0;

  int cases_vides[TAILLE_GRILLE * TAILLE_GRILLE];
  int scores[TAILLE_GRILLE * TAILLE_GRILLE];
  char symbole_joueur;
  int nombre_cases_vides =
      evaluer_coups_legaux(symbole, &symbole_joueur, cases_vides, scores);
  if (nombre_cases_vides == 0)
    return;

  int meilleur_score = -11;
  for (int i = 0; i < nombre_cases_vides; i++) {
    if (scores[i] > meilleur_score)
      meilleur_score = scores[i];
  }

  int meilleurs_coups[TAILLE_GRILLE * TAILLE_GRILLE];
  int autres_coups[TAILLE_GRILLE * TAILLE_GRILLE];
  int nombre_meilleurs = 0;
  int nombre_autres = 0;
  for (int i = 0; i < nombre_cases_vides; i++) {
    if (scores[i] == meilleur_score)
      meilleurs_coups[nombre_meilleurs++] = cases_vides[i];
    else
      autres_coups[nombre_autres++] = cases_vides[i];
  }

  int index_choisi;
  if (rand() % 100 < 70 || nombre_autres == 0)
    index_choisi = meilleurs_coups[rand() % nombre_meilleurs];
  else
    index_choisi = autres_coups[rand() % nombre_autres];

  int ligne_case = index_choisi / TAILLE_GRILLE;
  int colonne_case = index_choisi % TAILLE_GRILLE;
  grille[ligne_case][colonne_case] = symbole;
  *ligne = ligne_case + 1;
  *colonne = colonne_case + 1;
}

void jouer_ia_expert(char symbole, int *ligne, int *colonne) {
  *ligne = 0;
  *colonne = 0;

  int cases_vides[TAILLE_GRILLE * TAILLE_GRILLE];
  int scores[TAILLE_GRILLE * TAILLE_GRILLE];
  char symbole_joueur;
  int nombre_cases_vides =
      evaluer_coups_legaux(symbole, &symbole_joueur, cases_vides, scores);
  if (nombre_cases_vides == 0)
    return;

  int meilleur_score = -11;
  int meilleur_index = -1;

  for (int i = 0; i < nombre_cases_vides; i++) {
    if (scores[i] > meilleur_score) {
      meilleur_score = scores[i];
      meilleur_index = cases_vides[i];
    }
  }

  if (meilleur_index >= 0) {
    int ligne_case = meilleur_index / TAILLE_GRILLE;
    int colonne_case = meilleur_index % TAILLE_GRILLE;
    grille[ligne_case][colonne_case] = symbole;
    *ligne = ligne_case + 1;
    *colonne = colonne_case + 1;
  }
}
