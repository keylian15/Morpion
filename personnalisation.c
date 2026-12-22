#include "personnalisation.h"
#include "couleurs.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

const char *get_code_couleur(Couleur couleur) {
  switch (couleur) {
  case COULEUR_NOIR:
    return NOIR;
  case COULEUR_ROUGE:
    return ROUGE;
  case COULEUR_VERT:
    return VERT;
  case COULEUR_JAUNE:
    return JAUNE;
  case COULEUR_BLEU:
    return BLEU;
  case COULEUR_MAGENTA:
    return MAGENTA;
  case COULEUR_CYAN:
    return CYAN;
  case COULEUR_BLANC:
    return BLANC;
  default:
    return RESET;
  }
}

/* ---------- Initialisation joueur ---------- */

void initialiser_joueur(ConfigJoueur *j, int numero) {
  if (j == NULL) {
    return;
  }

  if (numero == 1) {
    j->caractere = 'X';
    j->couleur = COULEUR_ROUGE;
    strcpy(j->pseudo, "Le joueur 1");
    strcpy(j->message_victoire, "a gagné !");
    j->couleur_victoire = COULEUR_ROUGE;
  } else {
    j->caractere = 'O';
    j->couleur = COULEUR_CYAN;
    strcpy(j->pseudo, "Le joueur 2");
    strcpy(j->message_victoire, "a gagné !");
    j->couleur_victoire = COULEUR_CYAN;
  }
}

/* ---------- Initialisation plateau ---------- */

void initialiser_style_plateau(StylePlateau *s) {
  if (s == NULL) {
    return;
  }

  s->horizontal = '-';
  s->vertical = '|';
  s->croisement = '+';

  s->couleur_horizontal = COULEUR_BLANC;
  s->couleur_vertical = COULEUR_BLANC;
  s->couleur_croisement = COULEUR_BLANC;
}

/* ---------- Initialisation globale ---------- */

void initialiser_personnalisation(Personnalisation *p) {
  if (p == NULL) {
    return;
  }

  initialiser_joueur(&p->joueurs[0], 1);
  initialiser_joueur(&p->joueurs[1], 2);

  initialiser_style_plateau(&p->plateau);
}

void afficher_personnalisation(const Personnalisation *p) {
  if (p == NULL) {
    return;
  }

  /* Afficher les informations des joueurs */
  for (int i = 0; i < 2; i++) {
    printf("Joueur %d : %s'%c'" RESET " | Pseudo : %s"
           " | Message victoire : %s"
           " | Couleur caractere victoire : %s'%c'" RESET "\n",
           i + 1, get_code_couleur(p->joueurs[i].couleur),
           p->joueurs[i].caractere, p->joueurs[i].pseudo,
           p->joueurs[i].message_victoire,
           get_code_couleur(p->joueurs[i].couleur_victoire),
           p->joueurs[i].caractere);
  }

  /* Afficher les informations du plateau */
  printf("\nExemple de plateau avec les caractères choisis :\n");

  for (int ligne = 0; ligne < 3; ligne++) {
    printf(" %s %s%c%s %s %s%c%s %s \n", " ",
           get_code_couleur(p->plateau.couleur_vertical), p->plateau.vertical,
           RESET, " ", get_code_couleur(p->plateau.couleur_vertical),
           p->plateau.vertical, RESET, " ");

    if (ligne < 2) {
      printf(
          "%s%c%c%c%s%c%s%c%c%c%s%c%s%c%c%c\n", // ---+---+--- Par défaut
          get_code_couleur(p->plateau.couleur_horizontal), // Couleur
          p->plateau.horizontal, p->plateau.horizontal, p->plateau.horizontal, // 3 caracts
          get_code_couleur(p->plateau.couleur_croisement), // Couleur
          p->plateau.croisement, // Un caractère de croisement
          get_code_couleur(p->plateau.couleur_horizontal), // Couleur
          p->plateau.horizontal, p->plateau.horizontal, p->plateau.horizontal, // 3 caracts
          get_code_couleur(p->plateau.couleur_croisement), // Couleur
          p->plateau.croisement, // Un caractère de croisement
          get_code_couleur(p->plateau.couleur_horizontal), // Couleur
          p->plateau.horizontal, p->plateau.horizontal, p->plateau.horizontal); // 3 caracts
    }
  }

  printf("\n" RESET);

  afficher_message_compte_a_rebours("Retour menu...", 10);
}
