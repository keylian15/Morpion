#include "sauvegarde.h"
#include "grille.h"
#include "victoire.h"
#include <direct.h> /* _mkdir (Windows) */
#include <dirent.h> /* opendir / readdir (MinGW) */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DOSSIER_SAVES "saves"

/* ========== Utilitaires internes ========== */

/* Construit le chemin "saves/<id>.txt" dans buf. */
static void chemin_partie(char *buf, size_t taille, const char *id) {
  snprintf(buf, taille, DOSSIER_SAVES "/%s.txt", id);
}

/* ========== Creation / sauvegarde ========== */

/* Genere un id unique "AAAAMMJJ_HHMMSS" a partir de l'heure courante.
 * Cree le dossier saves/ s'il n'existe pas.
 * Si le fichier existe deja (deux parties dans la meme seconde),
 * ajoute un suffixe _2, _3... jusqu'a _99.
 * Retourne : 0 = ok (id rempli), -1 = erreur */
int generer_id(char *id, size_t taille) {
  char base[32];
  char chemin[64];
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);

  /* Date et heure formatees : le tri alphabetique = tri chronologique */
  if (tm == NULL || strftime(base, sizeof(base), "%Y%m%d_%H%M%S", tm) == 0)
    return -1;

  _mkdir(
      DOSSIER_SAVES); /* echoue si le dossier existe deja : sans importance */

  for (int n = 1; n <= 99; n++) {
    /* n == 1 : id sans suffixe ; ensuite _2, _3... */
    if (n == 1)
      snprintf(id, taille, "%s", base);
    else
      snprintf(id, taille, "%s_%d", base, n);

    chemin_partie(chemin, sizeof(chemin), id);

    /* Si on ne peut pas ouvrir en lecture, le fichier n'existe pas : nom libre
     */
    FILE *f = fopen(chemin, "r");
    if (f == NULL)
      return 0;
    fclose(f);
  }
  return -1; /* 99 collisions : abandon */
}

/* Reecrit entierement saves/<id>.txt a partir de la partie.
 * Format : en-tete "cle=valeur" puis une ligne "joueur ligne colonne" par coup.
 * Retourne : 0 = ok, -1 = erreur (id vide, ouverture ou fermeture echouee) */
int sauvegarder_partie(const Partie *p) {
  char chemin[64];

  /* Id vide = la creation a echoue : pas de sauvegarde pour cette partie */
  if (p->id[0] == '\0')
    return -1;

  chemin_partie(chemin, sizeof(chemin), p->id);

  FILE *f = fopen(chemin, "w"); /* "w" tronque le fichier : on reecrit tout */
  if (f == NULL)
    return -1;

  /* En-tete */
  fprintf(f, "mode=%s\n", p->mode);
  fprintf(f, "etat=%d\n", p->etat);

  /* Joueur 1 */
  fprintf(f, "\nj1_caractere=%u\n",
          (unsigned char)p->personnalisation.joueurs[0].caractere);
  fprintf(f, "j1_couleur=%d\n", p->personnalisation.joueurs[0].couleur);
  fprintf(f, "j1_pseudo=%s\n", p->personnalisation.joueurs[0].pseudo);
  fprintf(f, "j1_message_victoire=%s\n",
          p->personnalisation.joueurs[0].message_victoire);
  fprintf(f, "j1_couleur_victoire=%d\n",
          p->personnalisation.joueurs[0].couleur_victoire);

  /* Joueur 2 */
  fprintf(f, "\nj2_caractere=%u\n",
          (unsigned char)p->personnalisation.joueurs[1].caractere);
  fprintf(f, "j2_couleur=%d\n", p->personnalisation.joueurs[1].couleur);
  fprintf(f, "j2_pseudo=%s\n", p->personnalisation.joueurs[1].pseudo);
  fprintf(f, "j2_message_victoire=%s\n",
          p->personnalisation.joueurs[1].message_victoire);
  fprintf(f, "j2_couleur_victoire=%d\n",
          p->personnalisation.joueurs[1].couleur_victoire);

  /* Plateau */
  fprintf(f, "\nplateau_horizontal=%u\n",
          (unsigned char)p->personnalisation.plateau.horizontal);
  fprintf(f, "plateau_vertical=%u\n",
          (unsigned char)p->personnalisation.plateau.vertical);
  fprintf(f, "plateau_croisement=%u\n",
          (unsigned char)p->personnalisation.plateau.croisement);

  fprintf(f, "plateau_couleur_horizontal=%d\n",
          p->personnalisation.plateau.couleur_horizontal);
  fprintf(f, "plateau_couleur_vertical=%d\n",
          p->personnalisation.plateau.couleur_vertical);
  fprintf(f, "plateau_couleur_croisement=%d\n",
          p->personnalisation.plateau.couleur_croisement);

  /* Coups, dans l'ordre : la ligne N de cette section = le coup N */
  for (int i = 0; i < p->nb_coups; i++)
    fprintf(f, "%d %d %d\n", p->coups[i].joueur, p->coups[i].ligne,
            p->coups[i].colonne);

  /* fclose peut echouer (disque plein) : on remonte l'erreur */
  return (fclose(f) == 0) ? 0 : -1;
}

/* ========== Chargement ========== */

/* Cherche l'id de la partie la plus recente dans saves/.
 * Les ids etant "AAAAMMJJ_HHMMSS[_n]", le plus grand par ordre
 * alphabetique est le plus recent.
 * Retourne : 0 = ok (id rempli), -1 = aucune partie trouvee */
int derniere_partie(char *id, size_t taille) {
  DIR *d = opendir(DOSSIER_SAVES);
  if (d == NULL)
    return -1; /* dossier absent : aucune partie */

  char cand[64]; /* nom candidat, sans l'extension */
  struct dirent *e;
  id[0] = '\0'; /* vide = rien trouve pour l'instant */

  while ((e = readdir(d)) != NULL) {
    size_t len = strlen(e->d_name);

    /* On ne garde que les fichiers "*.txt" (ignore ".", "..", etc.) */
    if (len <= 4 || strcmp(e->d_name + len - 4, ".txt") != 0)
      continue;
    len -= 4; /* longueur du nom sans ".txt" */

    /* Nom trop long pour nos buffers : on l'ignore */
    if (len >= sizeof(cand) || len >= taille)
      continue;

    memcpy(cand, e->d_name, len);
    cand[len] = '\0';

    /* On garde le plus grand nom = le plus recent */
    if (id[0] == '\0' || strcmp(cand, id) > 0)
      snprintf(id, taille, "%s", cand);
  }
  closedir(d);

  return (id[0] != '\0') ? 0 : -1;
}

/* Rejoue les coups de p sur la grille globale, en verifiant leur coherence :
 *  - alternance stricte des joueurs (J1 commence)
 *  - ligne et colonne dans [1, 3]
 *  - case vide au moment du coup
 *  - aucun coup apres la fin de la partie
 * Met p->etat a jour avec l'etat recalcule.
 * Retourne : 0 = ok, -1 = incoherent */
static int rejouer_coups(Partie *p) {
  int etat = 3; /* partie en cours tant qu'aucun coup n'a ete rejoue */

  initialiser_grille();

  for (int i = 0; i < p->nb_coups; i++) {
    const Coup *c = &p->coups[i];
    int attendu = (i % 2 == 0) ? 1 : 2; /* coup 1 -> J1, coup 2 -> J2... */

    /* Validation du coup avant de toucher a la grille */
    if (c->joueur != attendu || c->ligne < 1 || c->ligne > 3 ||
        c->colonne < 1 || c->colonne > 3 ||
        grille[c->ligne - 1][c->colonne - 1] != ' ')
      return -1;

    /* On pose le symbole du joueur (les symboles sont dans l'en-tete) */
    grille[c->ligne - 1][c->colonne - 1] =
        (c->joueur == 1) ? p->personnalisation.joueurs[0].caractere
                         : p->personnalisation.joueurs[1].caractere;

    /* Meme verification qu'en jeu normal */
    etat = verifier_reussite(grille, c->joueur, i + 1);

    /* Partie finie mais il reste des coups dans le fichier : incoherent */
    if (etat != 3 && i != p->nb_coups - 1)
      return -1;
  }

  p->etat = etat;
  return 0;
}
/* Prochaine ligne non vide. 0 = fin de fichier */
static int ligne_suivante(FILE *f, char *buf, size_t taille) {
  while (fgets(buf, (int)taille, f) != NULL)
    if (buf[0] != '\n')
      return 1;
  return 0;
}

/* Lit la ligne suivante et renvoie ce qui suit la clé, ou NULL */
static char *lire_valeur(FILE *f, const char *cle, char *ligne, size_t taille) {
  size_t n = strlen(cle);

  if (!ligne_suivante(f, ligne, taille) || strncmp(ligne, cle, n) != 0)
    return NULL;

  ligne[strcspn(ligne, "\r\n")] = '\0';
  return ligne + n;
}

static int champ_texte(FILE *f, const char *cle, char *dest, size_t taille) {
  char ligne[256];
  const char *v = lire_valeur(f, cle, ligne, sizeof(ligne));

  if (v == NULL || strlen(v) >= taille)
    return 0;

  strcpy(dest, v);
  return 1;
}

static int champ_entier(FILE *f, const char *cle, int min, int max, int *val) {
  char ligne[256];
  char *fin;
  const char *v = lire_valeur(f, cle, ligne, sizeof(ligne));

  if (v == NULL)
    return 0;

  long n = strtol(v, &fin, 10);
  if (fin == v || *fin != '\0' || n < min || n > max)
    return 0;

  *val = (int)n;
  return 1;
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

static int charger_joueur(FILE *f, Partie *p, int i) {
  char k_car[32], k_coul[32], k_pseudo[32], k_msg[32], k_vic[32];
  int n = i + 1;

  snprintf(k_car, sizeof(k_car), "j%d_caractere=", n);
  snprintf(k_coul, sizeof(k_coul), "j%d_couleur=", n);
  snprintf(k_pseudo, sizeof(k_pseudo), "j%d_pseudo=", n);
  snprintf(k_msg, sizeof(k_msg), "j%d_message_victoire=", n);
  snprintf(k_vic, sizeof(k_vic), "j%d_couleur_victoire=", n);

  return champ_char(f, k_car, &p->personnalisation.joueurs[i].caractere) &&
         champ_couleur(f, k_coul, &p->personnalisation.joueurs[i].couleur) &&
         champ_texte(f, k_pseudo, p->personnalisation.joueurs[i].pseudo,
                     sizeof(p->personnalisation.joueurs[i].pseudo)) &&
         champ_texte(f, k_msg, p->personnalisation.joueurs[i].message_victoire,
                     sizeof(p->personnalisation.joueurs[i].message_victoire)) &&
         champ_couleur(f, k_vic,
                       &p->personnalisation.joueurs[i].couleur_victoire);
}

static int charger_plateau(FILE *f, Partie *p) {
  return champ_char(f, "plateau_horizontal=",
                    &p->personnalisation.plateau.horizontal) &&
         champ_char(
             f, "plateau_vertical=", &p->personnalisation.plateau.vertical) &&
         champ_char(f, "plateau_croisement=",
                    &p->personnalisation.plateau.croisement) &&
         champ_couleur(f, "plateau_couleur_horizontal=",
                       &p->personnalisation.plateau.couleur_horizontal) &&
         champ_couleur(f, "plateau_couleur_vertical=",
                       &p->personnalisation.plateau.couleur_vertical) &&
         champ_couleur(f, "plateau_couleur_croisement=",
                       &p->personnalisation.plateau.couleur_croisement);
}

static int charger_coups(FILE *f, Partie *p) {
  char ligne[256];
  int j, l, c;

  while (ligne_suivante(f, ligne, sizeof(ligne))) {
    if (p->nb_coups >= 9 || sscanf(ligne, "%d %d %d", &j, &l, &c) != 3)
      return 0;
    p->coups[p->nb_coups++] = (Coup){j, l, c};
  }
  return 1;
}

/* Charge une partie depuis saves/<id>.txt (id == NULL : la derniere).
 * Apres un chargement reussi : p est rempli, la grille globale est
 * reconstruite et p->etat est recalcule (donc fiable).
 * Retourne : CHARGER_OK, CHARGER_ABSENT (pas de fichier)
 *            ou CHARGER_CORROMPU (fichier illisible ou incoherent) */
int charger_partie(const char *id, Partie *p) {
  char cible[32];
  char chemin[64];
  int etat_fichier;

  if (p == NULL)
    return CHARGER_CORROMPU;

  if (id == NULL) {
    if (derniere_partie(cible, sizeof(cible)) != 0)
      return CHARGER_ABSENT;
  } else {
    snprintf(cible, sizeof(cible), "%s", id);
  }

  memset(p, 0, sizeof(*p)); //
  initialiser_personnalisation(&p->personnalisation);
  snprintf(p->id, sizeof(p->id), "%s", cible);
  chemin_partie(chemin, sizeof(chemin), cible);

  FILE *f = fopen(chemin, "r");
  if (f == NULL)
    return CHARGER_ABSENT;

  /* Meme ordre que sauvegarder_partie */
  int ok = champ_texte(f, "mode=", p->mode, sizeof(p->mode)) &&
           champ_entier(f, "etat=", 0, 3, &etat_fichier) &&
           charger_joueur(f, p, 0) && charger_joueur(f, p, 1) &&
           charger_plateau(f, p) && charger_coups(f, p);
  fclose(f);

  if (!ok || rejouer_coups(p) != 0 || p->etat != etat_fichier)
    return CHARGER_CORROMPU;

  return CHARGER_OK;
}