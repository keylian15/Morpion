#include <stdio.h>

#include "couleurs.h"
#include "grille.h"
#include "personnalisation.h"
#include "utils.h"

char grille[TAILLE_GRILLE][TAILLE_GRILLE];
/* Initialise la grille de morpion avec des espaces vides. */
void initialiser_grille(void) {
  int ligne;
  int colonne;

  for (ligne = 0; ligne < TAILLE_GRILLE; ligne++) {
    for (colonne = 0; colonne < TAILLE_GRILLE; colonne++)
      grille[ligne][colonne] = ' ';
  }
}

/* Affiche la grille de morpion. */
void afficher_grille(const Personnalisation *perso) {
  printf(EFFACER_ECRAN);
  afficher_logo("");
  afficher_grille_sans_clear(perso);
}

static void afficher_case(char c, const Personnalisation *perso) {
  const char *couleur = "";

  for (int i = 0; i < 2; i++)
    if (c == perso->joueurs[i].caractere)
      couleur = get_code_couleur(perso->joueurs[i].couleur);

  printf(" %s%c" RESET " ", couleur, c);
}

void afficher_grille_sans_clear(const Personnalisation *perso) {
  const char *coul_h = get_code_couleur(perso->plateau.couleur_horizontal);
  const char *coul_v = get_code_couleur(perso->plateau.couleur_vertical);
  const char *coul_x = get_code_couleur(perso->plateau.couleur_croisement);
  char h = perso->plateau.horizontal;

  for (int ligne = 0; ligne < TAILLE_GRILLE; ligne++) {
    for (int col = 0; col < TAILLE_GRILLE; col++) {
      afficher_case(grille[ligne][col], perso);
      if (col < TAILLE_GRILLE - 1)
        printf("%s%c" RESET, coul_v, perso->plateau.vertical);
    }
    printf("\n");

    if (ligne < TAILLE_GRILLE - 1) {
      for (int col = 0; col < TAILLE_GRILLE; col++) {
        printf("%s%c%c%c" RESET, coul_h, h, h, h);
        if (col < TAILLE_GRILLE - 1)
          printf("%s%c" RESET, coul_x, perso->plateau.croisement);
      }
      printf("\n");
    }
  }
  printf("\n");
}