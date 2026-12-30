
#include "victoire.h"
#include "couleurs.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

void afficher_resultat(const Partie *partie) {
  char messages_victoire[2][256];

  /* Vérifie que le pointeur vers la partie est valide. */
  if (partie == NULL) {
    return;
  }

  /* Construit les messages de victoire personnalisés des joueurs. */
  for (int i = 0; i < 2; i++) {
    snprintf(messages_victoire[i], sizeof(messages_victoire[i]),
             VERT "%s %s" RESET, partie->personnalisation.joueurs[i].pseudo,
             partie->personnalisation.joueurs[i].message_victoire);
  }

  int result = partie->etat;

  /* Vérifie que le résultat correspond à un état connu. */
  if (result >= 0 && result <= 2) {
    /* Si le joueur 2 gagne contre l'IA, affiche le message de l'IA. */
    if (result == 2 && strcmp(partie->mode, "2j") != 0) {
      result = 3;
    }

    /* Messages associés aux différents résultats :
     * 0 = match nul ; 1 = victoire joueur 1 ;
     * 2 = victoire joueur 2 ; 3 = victoire de l'IA. */
    const char *messages[] = {JAUNE_CLAIR "Match nul !" RESET,
                              messages_victoire[0], messages_victoire[1],
                              VERT "L'IA a gagné !" RESET};

    afficher_message_compte_a_rebours(messages[result], 60);
  }
}

/* fonction pour vérifier si une ligne est gagnante */

static int ligne_gagnante(char a, char b, char c) {
  return (a == b && b == c && a != ' ');
}

/* Retourne : 1 ou 2 = victoire du joueur correspondant, 0 = match nul (grille
 * pleine, pas de gagnant),3= partie en cours */
int verifier_reussite(const char board[3][3], int tour, int nb_coups) {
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