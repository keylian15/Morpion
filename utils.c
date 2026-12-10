#include "couleurs.h"
#include <stdio.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif

// ========== Fonctions utilitaires ==========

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
  printf("%s", msg); /* affiche le message */

  /* scanf retourne le nombre de conversions reussies :
   * 1 = entier lu ; 0 = texte non numerique ; EOF = fin de l'entree. */
  if (scanf("%d", val) != 1) {
    /* Saisie invalide : on jette la ligne fautive pour ne pas
     * relire la meme erreur au prochain appel.
     * Si on est en fin d'entree (EOF), il n'y a rien a vider. */
    if (!feof(stdin))
      vider_ligne();
    return 0;
  }

  vider_ligne();
  return 1;
}

/* Initialise la console pour permettre l'affichage des couleurs ANSI sur
 * Windows ainsi que les caractères spéciaux */
void init_console(void) {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8); /* accents en UTF-8 */

  HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD mode = 0;
  if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode))
    SetConsoleMode(
        h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING); /* couleurs ANSI */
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