#include "personnalisation.h"
#include "couleurs.h"
#include <direct.h> /* _mkdir (Windows) */
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define DOSSIER_CONFIG "config"
#define FICHIER_PERSO DOSSIER_CONFIG "/personnalisation.txt"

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
  } else {
    j->caractere = 'O';
    j->couleur = COULEUR_CYAN;
    strcpy(j->pseudo, "Le joueur 2");
    strcpy(j->message_victoire, "a gagné !");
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

/* ---------- Lecture / ecriture ---------- */

void ecrire_personnalisation(FILE *f, const Personnalisation *p) {
  const StylePlateau *s = &p->plateau;

  for (int i = 0; i < 2; i++) {
    const ConfigJoueur *j = &p->joueurs[i];
    int n = i + 1;

    fprintf(f, "\nj%d_caractere=%u\n", n, (unsigned char)j->caractere);
    fprintf(f, "j%d_couleur=%d\n", n, j->couleur);
    fprintf(f, "j%d_pseudo=%s\n", n, j->pseudo);
    fprintf(f, "j%d_message_victoire=%s\n", n, j->message_victoire);
  }

  fprintf(f, "\nplateau_horizontal=%u\n", (unsigned char)s->horizontal);
  fprintf(f, "plateau_vertical=%u\n", (unsigned char)s->vertical);
  fprintf(f, "plateau_croisement=%u\n", (unsigned char)s->croisement);
  fprintf(f, "plateau_couleur_horizontal=%d\n", s->couleur_horizontal);
  fprintf(f, "plateau_couleur_vertical=%d\n", s->couleur_vertical);
  fprintf(f, "plateau_couleur_croisement=%d\n", s->couleur_croisement);
}

static int champ_char(FILE *f, const char *cle, char *dest) {
  int v;
  if (!champ_entier(f, cle, 0, UCHAR_MAX, &v))
    return 0;
  *dest = (char)v;
  return 1;
}

static int champ_couleur(FILE *f, const char *cle, Couleur *dest) {
  int v;
  if (!champ_entier(f, cle, COULEUR_NOIR, COULEUR_BLANC, &v))
    return 0;
  *dest = (Couleur)v;
  return 1;
}

static int lire_joueur(FILE *f, ConfigJoueur *j, int n) {
  char k_car[32], k_coul[32], k_pseudo[32], k_msg[32];
  snprintf(k_car, sizeof(k_car), "j%d_caractere=", n);
  snprintf(k_coul, sizeof(k_coul), "j%d_couleur=", n);
  snprintf(k_pseudo, sizeof(k_pseudo), "j%d_pseudo=", n);
  snprintf(k_msg, sizeof(k_msg), "j%d_message_victoire=", n);

  return champ_char(f, k_car, &j->caractere) &&
         champ_couleur(f, k_coul, &j->couleur) &&
         champ_texte(f, k_pseudo, j->pseudo, sizeof(j->pseudo)) &&
         champ_texte(f, k_msg, j->message_victoire,
                     sizeof(j->message_victoire));
}

static int lire_plateau(FILE *f, StylePlateau *s) {
  return champ_char(f, "plateau_horizontal=", &s->horizontal) &&
         champ_char(f, "plateau_vertical=", &s->vertical) &&
         champ_char(f, "plateau_croisement=", &s->croisement) &&
         champ_couleur(f,
                       "plateau_couleur_horizontal=", &s->couleur_horizontal) &&
         champ_couleur(f, "plateau_couleur_vertical=", &s->couleur_vertical) &&
         champ_couleur(f,
                       "plateau_couleur_croisement=", &s->couleur_croisement);
}

int lire_personnalisation(FILE *f, Personnalisation *p) {
  return lire_joueur(f, &p->joueurs[0], 1) &&
         lire_joueur(f, &p->joueurs[1], 2) && lire_plateau(f, &p->plateau);
}

/* ---------- Fichier par defaut ---------- */

int charger_personnalisation(Personnalisation *p) {
  FILE *f = fopen(FICHIER_PERSO, "r");
  if (f == NULL)
    return CHARGER_ABSENT;

  /* Lecture dans une copie : *p reste intact si le fichier est corrompu */
  Personnalisation lue = {0};
  int ok = lire_personnalisation(f, &lue);
  fclose(f);

  if (!ok)
    return CHARGER_CORROMPU;

  *p = lue;
  return CHARGER_OK;
}

int sauvegarder_personnalisation(const Personnalisation *p) {
  _mkdir(DOSSIER_CONFIG); /* echoue s'il existe deja : sans importance */

  FILE *f = fopen(FICHIER_PERSO, "w");
  if (f == NULL)
    return -1;

  ecrire_personnalisation(f, p);
  return (fclose(f) == 0) ? 0 : -1;
}

/* ---------- Initialisation globale ---------- */

void initialiser_personnalisation(Personnalisation *p) {
  if (p == NULL) {
    return;
  }

  initialiser_joueur(&p->joueurs[0], 1);
  initialiser_joueur(&p->joueurs[1], 2);

  initialiser_style_plateau(&p->plateau);

  /* Le fichier remplace les valeurs par defaut ; on le cree s'il manque.
   * Un fichier corrompu n'est pas ecrase. */
  if (charger_personnalisation(p) == CHARGER_ABSENT)
    sauvegarder_personnalisation(p);
}

void afficher_personnalisation(const Personnalisation *p) {
  if (p == NULL) {
    return;
  }

  /* Afficher les informations des joueurs */
  for (int i = 0; i < 2; i++) {
    printf("Joueur %d : %s'%c'" RESET " | Pseudo : %s"
           " | Message victoire : %s" RESET "\n",
           i + 1, get_code_couleur(p->joueurs[i].couleur),
           p->joueurs[i].caractere, p->joueurs[i].pseudo,
           p->joueurs[i].message_victoire);
  }

  /* Afficher les informations du plateau */
  printf("\nExemple de plateau avec les caractères choisis :\n");

  for (int ligne = 0; ligne < 3; ligne++) {
    printf(" %s %s%c%s %s %s%c%s %s \n", " ",
           get_code_couleur(p->plateau.couleur_vertical), p->plateau.vertical,
           RESET, " ", get_code_couleur(p->plateau.couleur_vertical),
           p->plateau.vertical, RESET, " ");

    if (ligne < 2) {
      printf("%s%c%c%c%s%c%s%c%c%c%s%c%s%c%c%c\n", // ---+---+--- Par défaut
             get_code_couleur(p->plateau.couleur_horizontal), // Couleur
             p->plateau.horizontal, p->plateau.horizontal,
             p->plateau.horizontal,                           // 3 caracts
             get_code_couleur(p->plateau.couleur_croisement), // Couleur
             p->plateau.croisement, // Un caractère de croisement
             get_code_couleur(p->plateau.couleur_horizontal), // Couleur
             p->plateau.horizontal, p->plateau.horizontal,
             p->plateau.horizontal,                           // 3 caracts
             get_code_couleur(p->plateau.couleur_croisement), // Couleur
             p->plateau.croisement, // Un caractère de croisement
             get_code_couleur(p->plateau.couleur_horizontal), // Couleur
             p->plateau.horizontal, p->plateau.horizontal,
             p->plateau.horizontal); // 3 caracts
    }
  }

  printf("\n" RESET);

  afficher_message_compte_a_rebours("Retour menu...", 10);
}
