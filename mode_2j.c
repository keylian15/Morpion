
#include "couleurs.h"
#include "grille.h"

#include "partie.h"
#include "sauvegarde.h"
#include "victoire.h"
#include <stdbool.h>
#include <stdio.h>

/*fonction principal du jeu mode 2 joueurs*/

void deux_joueurs(Partie *p) {
  int ligne, colonne;
  int tour;
  char symbole;
  bool gameover = false;

  while (!gameover) {
    /* J1 commence toujours : nb_coups pair -> J1, impair -> J2 */
    tour = (p->nb_coups % 2 == 0) ? 1 : 2;
    symbole = (tour == 1) ? p->personnalisation.joueurs[0].caractere
                          : p->personnalisation.joueurs[1].caractere;

    /* Tour du joueur 1 ou 2 */
    printf("Tour de %s (joueur %d) (symbole: %c):\n", p->personnalisation.joueurs[tour - 1].pseudo, tour, symbole);

    while (!lire_case(&ligne, &colonne)) {
      if (feof(stdin))
        return;
      printf(
          ROUGE
          "Saisie invalide. Veuillez entrer un entier entre 1 et 3.\n" RESET);
    }

    /* On verifie que la case est vide */
    if (grille[ligne - 1][colonne - 1] != ' ') {
      printf(ROUGE "Case déjà occupée. Veuillez réessayer.\n" RESET);
      continue; // Recommence le tour du même joueur
    }

    grille[ligne - 1][colonne - 1] = symbole;
    // On enregistre le coup dans la partie
    p->coups[p->nb_coups++] = (Coup){tour, ligne, colonne};

    afficher_grille(&p->personnalisation);

    p->etat = verifier_reussite(grille, tour, p->nb_coups);
    sauvegarder_partie(p);

    if (p->etat != 3) {
      afficher_resultat(*p);
      gameover = true;
    }
  }
}
