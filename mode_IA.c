#include "IA.h"
#include "couleurs.h"
#include "grille.h"

#include "partie.h"
#include "sauvegarde.h"
#include "victoire.h"
#include <stdbool.h>
#include <stdio.h>

void partie_contre_ia(Partie *p, int niveau) {
  int ligne;
  int colonne;
  bool partie_terminee = false;

  while (!partie_terminee) {
    /* Le joueur humain commence toujours en tant que joueur 1. */
    int tour = (p->nb_coups % 2 == 0) ? 1 : 2;
    char symbole = (tour == 1) ? p->personnalisation.joueurs[0].caractere
                               : p->personnalisation.joueurs[1].caractere;

    /* Tour du joueur humain : saisie et verification de la case. */
    if (tour == 1) {
      printf("Votre tour (symbole: %c):\n", symbole);

      while (!lire_case(&ligne, &colonne)) {
        if (feof(stdin))
          return;
        printf(
            ROUGE
            "Saisie invalide. Veuillez entrer un entier entre 1 et 3.\n" RESET);
      }
      if (grille[ligne - 1][colonne - 1] != ' ') {
        printf(ROUGE "Case déjà occupée. Veuillez réessayer.\n" RESET);
        continue;
      }

      grille[ligne - 1][colonne - 1] = symbole;
    } else {
      if (niveau == 2)
        jouer_ia_moyenne(symbole, &ligne, &colonne, &p->personnalisation);
      else if (niveau == 3)
        jouer_ia_difficile(symbole, &ligne, &colonne);
      else if (niveau == 4)
        jouer_ia_expert(symbole, &ligne, &colonne);
      else
        jouer_ia_facile(symbole, &ligne, &colonne);
    }

    p->coups[p->nb_coups++] = (Coup){tour, ligne, colonne};
    afficher_grille(&p->personnalisation);

    p->etat = verifier_reussite(grille, tour, p->nb_coups);
    sauvegarder_partie(p);

    if (p->etat != 3) {
      afficher_resultat(*p);
      partie_terminee = true;
    }
  }
}
