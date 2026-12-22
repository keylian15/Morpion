#include "personnalisation.h"
#include "couleurs.h"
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
