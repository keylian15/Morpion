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
    strcpy(j->pseudo, "Joueur 1");
    strcpy(j->message_victoire, "a gagné !");
  } else {
    j->caractere = 'O';
    j->couleur = COULEUR_CYAN;
    strcpy(j->pseudo, "Joueur 2");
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
         lire_joueur(f, &p->joueurs[1], 2) &&
         p->joueurs[0].caractere != p->joueurs[1].caractere &&
         lire_plateau(f, &p->plateau);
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

void reinitialiser_personnalisation(Personnalisation *p) {
  if (p == NULL)
    return;

  initialiser_joueur(&p->joueurs[0], 1);
  initialiser_joueur(&p->joueurs[1], 2);
  initialiser_style_plateau(&p->plateau);

  sauvegarder_personnalisation(p);
}

/* Afficher les informations du plateau */
void afficher_plateau(const StylePlateau *p) {

  printf(GRAS JAUNE "  [ Plateau ]" RESET "\n");

  for (int ligne = 0; ligne < 3; ligne++) {
    printf("   %s %s%c%s %s %s%c%s %s \n", " ",
           get_code_couleur(p->couleur_vertical), p->vertical, RESET, " ",
           get_code_couleur(p->couleur_vertical), p->vertical, RESET, " ");

    if (ligne < 2) {
      printf("  %s%c%c%c%s%c%s%c%c%c%s%c%s%c%c%c\n",  // ---+---+--- Par défaut
             get_code_couleur(p->couleur_horizontal), // Couleur
             p->horizontal, p->horizontal,
             p->horizontal,                           // 3 caracts
             get_code_couleur(p->couleur_croisement), // Couleur
             p->croisement, // Un caractère de croisement
             get_code_couleur(p->couleur_horizontal), // Couleur
             p->horizontal, p->horizontal,
             p->horizontal,                           // 3 caracts
             get_code_couleur(p->couleur_croisement), // Couleur
             p->croisement, // Un caractère de croisement
             get_code_couleur(p->couleur_horizontal), // Couleur
             p->horizontal, p->horizontal,
             p->horizontal); // 3 caracts
    }
  }

  printf("\n" RESET);
}

/* Afficher les informations d'un joueur */
void afficher_joueur(const ConfigJoueur *j, int numero) {

  printf("  %s•" RESET " Joueur %d : %s'%c'" RESET " | Pseudo : %s"
         " | Message victoire : %s" RESET "\n",
         get_code_couleur(j->couleur), numero, get_code_couleur(j->couleur),
         j->caractere, j->pseudo, j->message_victoire);
}

void menu_personnalisation_joueur(ConfigJoueur *joueur, int num,
                                  char interdit) {
  int choix = 0;
  const char *message = "\n  " GRAS CYAN "1." RESET " Caractere\n"
                        "  " GRAS CYAN "2." RESET " Couleur\n"
                        "  " GRAS CYAN "3." RESET " Pseudo\n"
                        "  " GRAS CYAN "4." RESET " Message de victoire\n"
                        "  " GRAS CYAN "0." RESET " Retour\n"
                        "\n" GRAS CYAN "Choix : " RESET;

  while (1) {
    afficher_logo("Personnalisation");
    printf(GRAS JAUNE "  [ Joueur ]" RESET "\n");
    afficher_joueur(joueur, num);

    if (!lire_int(message, &choix)) {
      if (feof(stdin))
        return;

      afficher_message_compte_a_rebours(
          ROUGE "Choix invalide. Veuillez réessayer." RESET, 2);
      choix = 0;
      continue;
    }

    switch (choix) {
    case 0:
      return;

    case 1:
      modifier_caractere(&joueur->caractere, interdit);
      break;

    case 2:
      modifier_couleur(&joueur->couleur);
      break;

    case 3:
      modifier_pseudo(joueur);
      break;

    case 4:
      modifier_message_victoire(joueur);
      break;

    case 7:
      quitter_jeu();
      break;

    default:
      afficher_message_compte_a_rebours(ROUGE "Choix invalide." RESET, 2);
      break;
    }
  }
}

/* Afficher les informations de personnalisation */
void afficher_personnalisation(Personnalisation *p) {
  if (p == NULL) {
    return;
  }

  int choix = 0;
  const char *message =
      "  " GRAS CYAN "1." RESET " Joueur n°1\n"
      "  " GRAS CYAN "2." RESET " Joueur n°2\n"
      "  " GRAS CYAN "3." RESET " Plateau\n"
      "  " GRAS CYAN "4." RESET " Réinitialiser\n"
      "  " GRAS CYAN "0." RESET " Retour" FAIBLE GRIS
      " (Sauvegarde automatiquement)\n" RESET "\n" GRAS CYAN "Choix : " RESET;

  while (1) {
    afficher_logo("Personnalisation");

    // Afficher les informations des joueurs
    printf(GRAS JAUNE "  [ Joueurs ]" RESET "\n");
    afficher_joueur(&p->joueurs[0], 1);
    afficher_joueur(&p->joueurs[1], 2);

    printf("\n");

    // Afficher les informations du plateau
    afficher_plateau(&p->plateau);

    if (!lire_int(message, &choix)) // Lire le choix de l'utilisateur
    {
      if (feof(stdin)) // Fin d'entree, ctrl+D ou ctrl+Z
        break;
      afficher_message_compte_a_rebours(
          ROUGE "Choix invalide. Veuillez réessayer." RESET, 2);
      choix = 0;
      continue;
    }

    switch (choix) {
    case 0: { // Retour menu
      sauvegarder_personnalisation(p);
      afficher_message_compte_a_rebours("Sauvegarde en cours...", 3);
      return;
    }
    case 1: { // Personnalisation joueur 1
      menu_personnalisation_joueur(&p->joueurs[0], 1, p->joueurs[1].caractere);
      break;
    }
    case 2: { // Personnalisation Joueur 2
      menu_personnalisation_joueur(&p->joueurs[1], 2, p->joueurs[0].caractere);
      break;
    }
    case 3: { // Personnalisation Plateau
      menu_personnalisation_plateau(&p->plateau);
      break;
    }
    case 4: {
      reinitialiser_personnalisation(p);
      break;
    }
    case 7: { // Quitter le jeu
      quitter_jeu();
      break;
    }
    default: { // Default
      afficher_message_compte_a_rebours(
          ROUGE "Choix invalide. Veuillez réessayer." RESET, 2);
      break;
    }
    }
  }

  afficher_message_compte_a_rebours("Retour menu...", 10);
}

void modifier_couleur(Couleur *c) {

  int couleur;
  const char *message =
      "\n  " GRAS CYAN "1." RESET " " ROUGE "Rouge" RESET "\n"
      "  " GRAS CYAN "2." RESET " " VERT "Vert" RESET "\n"
      "  " GRAS CYAN "3." RESET " " JAUNE "Jaune" RESET "\n"
      "  " GRAS CYAN "4." RESET " " BLEU "Bleu" RESET "\n"
      "  " GRAS CYAN "5." RESET " " MAGENTA "Magenta" RESET "\n"
      "  " GRAS CYAN "6." RESET " " CYAN "Cyan" RESET "\n"
      "  " GRAS CYAN "7." RESET " " BLANC "Blanc" RESET "\n"
      "  " GRAS CYAN "0." RESET " Annuler\n\n" GRAS CYAN "Choix : " RESET;

  while (1) {
    if (!lire_int(message, &couleur)) {
      if (feof(stdin)) { /* Fin d'entree, Ctrl+D ou Ctrl+Z */
        return;
      }

      afficher_message_compte_a_rebours(
          ROUGE "Saisie invalide. Veuillez réessayer." RESET, 2);
      continue;
    }

    break;
  }

  if (couleur == 0) {
    return;
  }
  if (couleur < 1 || couleur > COULEUR_BLANC) {
    return;
  }

  *c = couleur;
  return;
};

void modifier_pseudo(ConfigJoueur *joueur) {
  char pseudo[32];
  const char *message = "\nNouveau pseudo " FAIBLE GRIS "(0 : retour): " RESET;

  while (1) {
    if (!lire_chaine(message, pseudo, sizeof(pseudo))) {
      if (feof(stdin)) { /* Fin d'entree, Ctrl+D ou Ctrl+Z */
        return;
      }

      afficher_message_compte_a_rebours(
          ROUGE "Saisie invalide. Veuillez réessayer." RESET, 2);
      continue;
    }

    break;
  }

  if (strcmp(pseudo, "0") == 0) {
    return;
  } else if (strcmp(pseudo, "7") == 0) {
    quitter_jeu();
  };

  strcpy(joueur->pseudo, pseudo);
}

void modifier_message_victoire(ConfigJoueur *joueur) {
  char message_victoire[128] = "";
  const char *message =
      "\nNouveau message de victoire " FAIBLE GRIS "(0 : retour): " RESET;

  while (1) {
    if (!lire_chaine(message, message_victoire, sizeof(message_victoire))) {
      if (feof(stdin)) { /* Fin d'entree, Ctrl+D ou Ctrl+Z */
        return;
      }

      afficher_message_compte_a_rebours(
          ROUGE "Saisie invalide. Veuillez réessayer." RESET, 2);
      continue;
    }
    break;
  }

  if (strcmp(message_victoire, "0") == 0) {
    return;
  } else if (strcmp(message_victoire, "7") == 0) {
    quitter_jeu();
  };

  strcpy(joueur->message_victoire, message_victoire);
};

void modifier_caractere(char *caractere, char interdit) {
  char saisie;
  const char *message =
      "\nNouveau caractère " FAIBLE GRIS "(0 : retour): " RESET;

  while (1) {
    if (!lire_char(message, &saisie)) {
      if (feof(stdin)) /* Fin d'entree, Ctrl+D ou Ctrl+Z */
        return;

      afficher_message_compte_a_rebours(
          ROUGE "Saisie invalide. Veuillez réessayer." RESET, 2);
      continue;
    }

    if (saisie == '0')
      return;

    if (saisie == '7')
      quitter_jeu();

    if (saisie == interdit) {
      afficher_message_compte_a_rebours(
          ROUGE "Symbole déjà pris par l'autre joueur." RESET, 2);
      continue;
    }

    *caractere = saisie;
    return;
  }
}

void menu_personnalisation_plateau(StylePlateau *p) {
  int choix = 0;
  const char *message = "  " GRAS CYAN "1." RESET " Caractère horizontal\n"
                        "  " GRAS CYAN "2." RESET " Couleur horizontale\n"
                        "  " GRAS CYAN "3." RESET " Caractère vertical\n"
                        "  " GRAS CYAN "4." RESET " Couleur verticale\n"
                        "  " GRAS CYAN "5." RESET " Caractère croisement\n"
                        "  " GRAS CYAN "6." RESET " Couleur croisement\n"
                        "  " GRAS CYAN "0." RESET " Retour\n"
                        "\n" GRAS CYAN "Choix : " RESET;

  while (1) {
    afficher_logo("Personnalisation");
    afficher_plateau(p);

    if (!lire_int(message, &choix)) {
      if (feof(stdin))
        return;

      afficher_message_compte_a_rebours(
          ROUGE "Choix invalide. Veuillez réessayer." RESET, 2);
      choix = 0;
      continue;
    }

    switch (choix) {
    case 0: // Retour
      return;

    case 1: // Caract Horizontal
      modifier_caractere(&p->horizontal, '\0');
      break;

    case 2: // Couleur Horizontal
      modifier_couleur(&p->couleur_horizontal);
      break;

    case 3: // Caract Verticale
      modifier_caractere(&p->vertical, '\0');
      break;

    case 4: // Couleur Verticale
      modifier_couleur(&p->couleur_vertical);
      break;

    case 5: // Caract Croisement
      modifier_caractere(&p->croisement, '\0');
      break;

    case 6: // Couleur Croisement
      modifier_couleur(&p->couleur_croisement);
      break;

    case 7:
      quitter_jeu();
      break;

    default:
      afficher_message_compte_a_rebours(ROUGE "Choix invalide." RESET, 2);
      break;
    }
  }
}