
#ifndef PERSONNALISATION_H
#define PERSONNALISATION_H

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
  Couleur couleur_victoire; /* Couleur de la ligne/colonne/diagonale gagnante */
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
void initialiser_joueur(ConfigJoueur *j, int numero);
void initialiser_style_plateau(StylePlateau *s);
void afficher_personnalisation(const Personnalisation *p);

#endif
