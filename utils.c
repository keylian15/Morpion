#include "utils.h"
#include "couleurs.h"
#include <limits.h> // INT_MIN, INT_MAX
#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h> // strtol
#include <string.h>
#include <string.h> // strchr

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif

// ========== Fonctions utilitaires ==========

/* Quitte le jeu simplement. */
void quitter_jeu(void) {
  printf("Fermeture du jeu. Merci d'avoir joué !\n");
  exit(0);
}

/* Fonction pour vider la ligne, jette les caractères jusqu'au prochain retour à
 * la ligne */
static void vider_ligne(void) {
  int ch;
  while ((ch = getchar()) != '\n' && ch != EOF)
    ;
}

/**
 * @brief Affiche un message puis lit un entier saisi par l'utilisateur.
 *
 * Affiche @p msg, puis lit un entier sur l'entrée standard avec `scanf`.
 * En cas de saisie invalide (texte non numérique), la ligne fautive est
 * vidée pour ne pas relire la même erreur au prochain appel. En fin
 * d'entrée (EOF), il n'y a rien à vider.
 *
 * @param[in]  msg Message affiché avant la saisie (ne doit pas être NULL).
 * @param[out] val Pointeur vers l'entier où stocker la valeur lue.
 *                 Sa valeur n'est pas garantie si la saisie est invalide.
 *
 * @return 1 si la saisie est valide, 0 sinon (saisie invalide ou fin d'entrée).
 *
 * @note En cas de retour 0, utiliser `feof(stdin)` pour distinguer une
 *       saisie invalide d'une fin d'entrée.
 */
int lire_int(const char *msg, int *val) {
  char buffer[64];
  char *fin;

  printf("%s", msg); /* affiche le message */

  /* Lit une ligne depuis l'entree standard.
   * Retourne 0 en cas d'erreur ou de fin d'entree (EOF). */
  if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
    return 0;
  }

  /* Vérifie que la saisie tient sur une seule ligne.
   * Si aucun retour à la ligne n'est trouvé, le tampon est trop petit :
   * on vide le reste de la ligne et on refuse la saisie. */
  char *newline = strchr(buffer, '\n');
  if (newline == NULL) {
    vider_ligne();
    return 0;
  }
  *newline = '\0';

  /* Refuse une saisie vide. */
  if (buffer[0] == '\0') {
    return 0;
  }

  /* Convertit la saisie en entier et vérifie que :
   * - la conversion a réussi ;
   * - aucun caractère invalide ne suit le nombre ;
   * - la valeur tient dans un int. */
  long long nombre = strtoll(buffer, &fin, 10);

  if (*fin != '\0' || fin == buffer || nombre < INT_MIN || nombre > INT_MAX) {
    return 0;
  }

  *val = (int)nombre; /* stocke l'entier converti */
  return 1;
}

int lire_char(const char *msg, char *val) {
  char buffer[64];

  printf("%s", msg); /* affiche le message */

  /* Lit une ligne depuis l'entree standard.
   * Retourne 0 en cas d'erreur ou de fin d'entree (EOF). */
  if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
    return 0;
  }

  /* Vérifie que la saisie tient sur une seule ligne.
   * Si aucun retour à la ligne n'est trouvé, on vide le reste
   * de la ligne et on refuse la saisie. */
  char *newline = strchr(buffer, '\n');
  if (newline == NULL) {
    vider_ligne();
    return 0;
  }
  *newline = '\0';

  /* Refuse une saisie vide ou contenant plusieurs caractères. */
  if (buffer[0] == '\0' || buffer[1] != '\0') {
    return 0;
  }

  *val = buffer[0]; /* stocke le caractère saisi */
  return 1;
}

int lire_chaine(const char *msg, char *val, int taille) {
  printf("%s", msg); /* affiche le message */

  /* Lit une ligne depuis l'entree standard.
   * Retourne 0 en cas d'erreur ou de fin d'entree (EOF). */
  if (fgets(val, taille, stdin) == NULL) {
    return 0;
  }

  /* Vérifie que le retour à la ligne a été lu.
   * Si aucun retour n'est trouvé, la saisie dépasse la taille autorisée :
   * on vide le reste de la ligne et on refuse la saisie. */
  char *fin = strchr(val, '\n');

  if (fin == NULL) {
    vider_ligne();
    return 0;
  }

  *fin = '\0'; /* supprime le retour à la ligne */

  /* Refuse une chaîne vide. */
  if (val[0] == '\0') {
    return 0;
  }

  return 1;
}

/* Fonction pour lire la case du morpion (ligne et colonne entre 1 et 3)*/
int lire_case(int *ligne, int *colonne) {
  if (!lire_int("Entrez la ligne (1-3) : ", ligne)) {
    return 0;
  }

  if (*ligne == 7) {
    quitter_jeu();
  }
  if (*ligne < 1 || *ligne > 3) {
    return 0;
  }

  if (!lire_int("Entrez la colonne (1-3) : ", colonne)) {
    return 0; // Retourne 0 si la valeur entrée n'est pas un entier
  }

  if (*colonne == 7) {
    quitter_jeu(); // Quitte le jeu si l'utilisateur entre 7
  }
  if (*colonne < 1 || *colonne > 3) {
    return 0;
  }
  return 1; // Retourne 1 si la lecture est réussie
}

/* Initialise la console pour permettre l'affichage des couleurs ANSI sur
 * Windows ainsi que les caractères spéciaux */
void init_console(void) {
#ifdef _WIN32
  SetConsoleCP(CP_UTF8);       /* accents saisis au clavier */
  SetConsoleOutputCP(CP_UTF8); /* accents affichés */

  HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD mode = 0;
  if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode))
    SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

/* Attend ms millisecondes, par pas de 50 ms.
 * Retourne 1 si une touche a été pressée (et vide le buffer clavier), 0 sinon.
 */
static int attendre_ou_touche(int ms) {
#ifdef _WIN32
  for (int t = 0; t < ms; t += 50) {
    if (_kbhit()) {
      while (_kbhit())
        _getch();

      return 1;
    }
    Sleep(50);
  }
#endif
  return 0;
}

/* Affiche msg suivi d'un compte à rebours "(retour menu dans Ns)".
 * Seule la ligne courante est effacée à chaque seconde (EFFACER_LIGNE).
 * Appuyer sur une touche interrompt le compte à rebours.
 * msg contient déjà ses couleurs, ex : VERT "Bravo !" RESET */
void afficher_message_compte_a_rebours(const char *msg, int duree) {
  for (int s = duree; s > 0; s--) {
    printf(EFFACER_LIGNE
           "%s " FAIBLE GRIS
           "(retour menu dans %ds, appuie sur une touche pour passer)" RESET,
           msg, s);
    fflush(stdout); /* pas de \n : on force l'affichage */

    // cppcheck-suppress knownConditionTrueFalse
    if (attendre_ou_touche(1000))
      break;
  }
}

#define LARGEUR_LOGO 46 /* nombre de ═ entre les deux coins */

/* Compte les caractères (pas les octets) : indispensable pour les accents
 * UTF-8. On ignore les octets de continuation (10xxxxxx). */
static int longueur_utf8(const char *s) {
  int n = 0;
  for (; *s; s++)
    if (((unsigned char)*s & 0xC0) != 0x80)
      n++;
  return n;
}

/* Affiche le logo "MORPION" ; si msg n'est pas vide : "MORPION : msg".
 * Le texte est centré, la boîte garde toujours la même largeur. */
void afficher_logo(const char *msg) {
  printf(EFFACER_ECRAN);

  char titre[64];

  if (msg != NULL && msg[0] != '\0')
    snprintf(titre, sizeof(titre), "MORPION : %s", msg);
  else
    snprintf(titre, sizeof(titre), "MORPION");

  int len = longueur_utf8(titre);
  int gauche = (LARGEUR_LOGO - len) / 2;
  if (gauche < 0)
    gauche = 0;
  int droite = LARGEUR_LOGO - len - gauche;
  if (droite < 0)
    droite = 0;

  printf(GRAS CYAN "╔══════════════════════════════════════════════╗" RESET
                   "\n");
  printf(GRAS CYAN "║" RESET GRAS BLANC_CLAIR "%*s%s%*s" RESET GRAS CYAN
                   "║" RESET "\n",
         gauche, "", titre, droite, "");
  printf(GRAS CYAN "╚══════════════════════════════════════════════╝" RESET
                   "\n\n");
}

/* ========== Lecture de fichiers "cle=valeur" ========== */

/* Prochaine ligne non vide. 0 = fin de fichier */
int ligne_suivante(FILE *f, char *buf, size_t taille) {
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

int champ_texte(FILE *f, const char *cle, char *dest, size_t taille) {
  char ligne[256];
  const char *v = lire_valeur(f, cle, ligne, sizeof(ligne));

  if (v == NULL || strlen(v) >= taille)
    return 0;

  strcpy(dest, v);
  return 1;
}

int champ_entier(FILE *f, const char *cle, int min, int max, int *val) {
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
