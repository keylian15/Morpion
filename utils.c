#ifdef _WIN32
#include <windows.h>
#endif

#include <stdio.h>
#include <string.h>
#include "couleurs.h"
#include <unistd.h>
#include <conio.h> /* _kbhit, _getch */

// ========== Fonctions utilitaires ==========

/* Fonction pour vider la ligne, jette les caractères jusqu'au prochain retour à la ligne */
static void vider_ligne(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

/* Affiche un message et demande un entier a l'utilisateur et le stocke dans *val.
 * Retourne 1 si la saisie est valide, 0 sinon (saisie invalide ou fin d'entree). */
int lire_int(const char *msg, int *val)
{
    printf("%s", msg); /* affiche le message */

    /* scanf retourne le nombre de conversions reussies :
     * 1 = entier lu ; 0 = texte non numerique ; EOF = fin de l'entree. */
    if (scanf("%d", val) != 1)
    {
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

/* Initialise la console pour permettre l'affichage des couleurs ANSI sur Windows ainsi que les caractères spéciaux */
void init_console(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); /* accents en UTF-8 */

    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING); /* couleurs ANSI */
#endif
}

/* Attend ms millisecondes, par pas de 50 ms.
 * Retourne 1 si une touche a été pressée (et vide le buffer clavier), 0 sinon. */
static int attendre_ou_touche(int ms)
{
    for (int t = 0; t < ms; t += 50)
    {
        if (_kbhit())
        {
            while (_kbhit())
                _getch(); /* on consomme la touche pour qu'elle ne parasite pas le menu */
            return 1;
        }
        Sleep(50);
    }
    return 0;
}

/* Affiche msg suivi d'un compte à rebours "(retour menu dans Ns)".
 * Seule la ligne courante est effacée à chaque seconde (EFFACER_LIGNE).
 * Appuyer sur une touche interrompt le compte à rebours.
 * msg contient déjà ses couleurs, ex : VERT "Bravo !" RESET */
void afficher_message_compte_a_rebours(const char *msg, int duree)
{
    for (int s = duree; s > 0; s--)
    {
        printf(EFFACER_LIGNE "%s " FAIBLE GRIS "(retour menu dans %ds, appuie sur une touche pour passer)" RESET, msg, s);
        fflush(stdout); /* pas de \n : on force l'affichage */

        if (attendre_ou_touche(1000))
            break;
    }

    /* Fin : on réaffiche le message seul, et on passe à la ligne */
    printf(EFFACER_LIGNE "%s\n", msg);
}


#define LARGEUR_LOGO 46 /* nombre de ═ entre les deux coins */

/* Compte les caractères (pas les octets) : indispensable pour les accents UTF-8.
 * On ignore les octets de continuation (10xxxxxx). */
static int longueur_utf8(const char *s)
{
    int n = 0;
    for (; *s; s++)
        if (((unsigned char)*s & 0xC0) != 0x80)
            n++;
    return n;
}

/* Affiche le logo "MORPION" ; si msg n'est pas vide : "MORPION : msg".
 * Le texte est centré, la boîte garde toujours la même largeur. */
void afficher_logo(const char *msg)
{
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

    printf(GRAS CYAN "╔══════════════════════════════════════════════╗" RESET "\n");
    printf(GRAS CYAN "║" RESET GRAS BLANC_CLAIR "%*s%s%*s" RESET GRAS CYAN "║" RESET "\n",
           gauche, "", titre, droite, "");
    printf(GRAS CYAN "╚══════════════════════════════════════════════╝" RESET "\n\n");
}