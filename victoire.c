
#include "victoire.h"
#include "couleurs.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

void afficher_resultat(Partie partie) {
  char message_j1[256];
  snprintf(message_j1, sizeof(message_j1), VERT "%s %s" RESET,
           partie.personnalisation.joueurs[0].pseudo,
           partie.personnalisation.joueurs[0].message_victoire);

  char message_j2[256];
  snprintf(message_j2, sizeof(message_j2), VERT "%s %s" RESET,
           partie.personnalisation.joueurs[1].pseudo,
           partie.personnalisation.joueurs[1].message_victoire);

  const char *messages[] = {JAUNE_CLAIR "Match nul !" RESET, message_j1,
                            message_j2, VERT "L'IA a gagné !" RESET};

  int result = partie.etat;

  if (result >= 0 && result <= 2) {
    // Si le résultat est 2 et qu'on est en mode != "2j" on affiche autre chose
    if (result == 2 && strcmp(partie.mode, "2j") != 0)
      result = 3; // On change le résultat pour afficher le message de l'IA
    afficher_message_compte_a_rebours(messages[result], 60);
  }
}

/* fonction pour vérifier si une ligne est gagnante */

static int ligne_gagnante(char a, char b, char c) {
  return (a == b && b == c && a != ' ');
}

/* Retourne : 1 ou 2 = victoire du joueur correspondant, 0 = match nul (grille
 * pleine, pas de gagnant),3= partie en cours */
int verifier_reussite(char board[3][3], int tour, int nb_coups) {
  for (int i = 0; i < 3; i++) {
    /* Lignes */
    if (ligne_gagnante(board[i][0], board[i][1], board[i][2]))
      return tour; /* numero du joueur gagnant */

    /* Colonnes */
    if (ligne_gagnante(board[0][i], board[1][i], board[2][i]))
      return tour;
  }

  /* Diagonales */
  if (ligne_gagnante(board[0][0], board[1][1], board[2][2]))
    return tour;
  if (ligne_gagnante(board[0][2], board[1][1], board[2][0]))
    return tour;

  /* Pas de gagnant : nul si la grille est pleine (9 coups), sinon on continue
   */
  return (nb_coups < 9) ? 3 : 0;
}