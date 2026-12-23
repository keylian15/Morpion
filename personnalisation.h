
#ifndef PERSONNALISATION_H
#define PERSONNALISATION_H

#include "utils.h" /* CHARGER_*, FILE */

/* ---------- Couleurs ---------- */

typedef enum {
  COULEUR_NOIR,
  COULEUR_ROUGE,
  COULEUR_VERT,
  COULEUR_JAUNE,
  COULEUR_BLEU,
  COULEUR_MAGENTA,
  COULEUR_CYAN,
  COULEUR_BLANC
} Couleur;

/* ---------- Configuration joueur ---------- */

typedef struct {
  char caractere;             /* Symbole du joueur */
  Couleur couleur;            /* Couleur du pion */
  char pseudo[32];            /* Pseudo du joueur */
  char message_victoire[128]; /* Message personnalisé */
} ConfigJoueur;

/* ---------- Style du plateau ---------- */

typedef struct {
  char horizontal; /* Par défaut : '-' */
  char vertical;   /* Par défaut : '|' */
  char croisement; /* Par défaut : '+' */

  Couleur couleur_horizontal;
  Couleur couleur_vertical;
  Couleur couleur_croisement;
} StylePlateau;

/* ---------- Personnalisation globale ---------- */

typedef struct {
  ConfigJoueur joueurs[2];
  StylePlateau plateau;
} Personnalisation;

void initialiser_personnalisation(Personnalisation *p);
void reinitialiser_personnalisation(Personnalisation *p);
void initialiser_joueur(ConfigJoueur *j, int numero);
void initialiser_style_plateau(StylePlateau *s);
void afficher_personnalisation(Personnalisation *p);
void afficher_plateau(const StylePlateau *p);
void afficher_joueur(const ConfigJoueur *j, int numero);
void menu_personnalisation_joueur(ConfigJoueur *joueur, int num, char interdit);
void modifier_couleur(Couleur *c);
void modifier_pseudo(ConfigJoueur *joueur);
/* interdit : symbole refuse ('\0' = aucun) */
void modifier_caractere(char *caractere, char interdit);
void modifier_message_victoire(ConfigJoueur *joueur);
void menu_personnalisation_plateau(StylePlateau *p);
const char *get_code_couleur(Couleur couleur);

/* Bloc "cle=valeur" commun aux parties et a la config. lire : 1 = ok, 0 = ko */
void ecrire_personnalisation(FILE *f, const Personnalisation *p);
int lire_personnalisation(FILE *f, Personnalisation *p);

/* config/personnalisation.txt
 * charger : CHARGER_OK, CHARGER_ABSENT ou CHARGER_CORROMPU
 * sauvegarder : 0 = ok, -1 = erreur */
int charger_personnalisation(Personnalisation *p);
int sauvegarder_personnalisation(const Personnalisation *p);

#endif
