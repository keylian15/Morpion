#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "historique.h"
#include "couleurs.h"
#include "grille.h"
#include "mode_2j.h"
#include "mode_IA.h"
#include "sauvegarde.h"
#include "utils.h"
#include "victoire.h"

#define DOSSIER_SAVES "saves"

/* ========== Libelles ========== */

static int est_contre_ia(const char *mode)
{
    return strcmp(mode, "ordi") == 0 || strcmp(mode, "ia_mid") == 0;
}

static const char *libelle_mode(const char *mode)
{
    if (strcmp(mode, "ordi") == 0)
        return "Contre l'IA facile";
    if (strcmp(mode, "ia_mid") == 0)
        return "Contre l'IA moyenne";
    return "Deux joueurs";
}

/* Texte colore de l'etat d'une partie (en mode IA, le joueur 2 est l'IA). */
static const char *libelle_etat(const Partie *p)
{
    switch (p->etat)
    {
    case 0:
        return ROUGE "Match nul" RESET;
    case 1:
        return VERT "Victoire Joueur 1" RESET;
    case 2:
        return est_contre_ia(p->mode) ? VERT "Victoire IA" RESET
                                      : VERT "Victoire Joueur 2" RESET;
    default:
        return JAUNE "En cours" RESET;
    }
}

/* "AAAAMMJJ_HHMMSS[_n]" -> "AAAA-MM-JJ HH:MM:SS" (id brut si format inattendu). */
static void formater_date(const char *id, char *buf, size_t taille)
{
    int a, mo, j, h, mi, s;

    if (sscanf(id, "%4d%2d%2d_%2d%2d%2d", &a, &mo, &j, &h, &mi, &s) == 6)
        snprintf(buf, taille, "%04d-%02d-%02d %02d:%02d:%02d", a, mo, j, h, mi, s);
    else
        snprintf(buf, taille, "%s", id);
}

static void afficher_entry(const Partie *p, int numero)
{
    char date[40];
    formater_date(p->id, date, sizeof(date));

    printf(" " GRAS CYAN "Partie N° %d" RESET " | %s | %-19s | J1 '%c' | J2 '%c' | %s\n",
           numero, date, libelle_mode(p->mode), p->j1, p->j2, libelle_etat(p));
}

/* ========== Chargement de la liste ========== */

/* Extrait l'id d'un nom de fichier "<id>.txt".
 * Retourne 1 si le nom est une sauvegarde de partie, 0 sinon
 * (autre extension, nom trop long, "index.txt"). */
static int extraire_id(const char *nom, char *id, size_t taille)
{
    size_t len = strlen(nom);

    if (len <= 4 || strcmp(nom + len - 4, ".txt") != 0)
        return 0;
    len -= 4;
    if (len >= taille)
        return 0;

    memcpy(id, nom, len);
    id[len] = '\0';
    return strcmp(id, "index") != 0;
}

/* Tri decroissant sur l'id : le nom "AAAAMMJJ_HHMMSS" trie par date. */
static int comparer_recent(const void *a, const void *b)
{
    return strcmp(((const Partie *)b)->id, ((const Partie *)a)->id);
}

/* Charge toutes les parties lisibles et non vides de saves/, triees de la
 * plus recente a la plus ancienne. *liste est alloue (a liberer avec free).
 * *ignorees = nombre de fichiers illisibles ou incoherents.
 * La grille globale est restauree (charger_partie l'ecrase).
 * Retourne : nombre de parties, ou -1 si memoire insuffisante. */
static int charger_toutes(Partie **liste, int *ignorees)
{
    char grille_sauvee[TAILLE_GRILLE][TAILLE_GRILLE];
    struct dirent *e;
    int n = 0;
    int capacite = 0;

    *liste = NULL;
    *ignorees = 0;

    DIR *d = opendir(DOSSIER_SAVES);
    if (d == NULL)
        return 0;

    memcpy(grille_sauvee, grille, sizeof(grille));

    while ((e = readdir(d)) != NULL)
    {
        char id[32];
        Partie p;

        if (!extraire_id(e->d_name, id, sizeof(id)))
            continue;

        if (charger_partie(id, &p) != CHARGER_OK)
        {
            (*ignorees)++;
            continue;
        }

        /* Partie creee mais jamais jouee : rien a revoir */
        if (p.nb_coups == 0)
            continue;

        if (n == capacite)
        {
            int nouvelle = (capacite == 0) ? 16 : capacite * 2;
            Partie *tmp = realloc(*liste, (size_t)nouvelle * sizeof(Partie));
            if (tmp == NULL)
            {
                free(*liste);
                *liste = NULL;
                closedir(d);
                memcpy(grille, grille_sauvee, sizeof(grille));
                return -1;
            }
            *liste = tmp;
            capacite = nouvelle;
        }
        (*liste)[n++] = p;
    }
    closedir(d);
    memcpy(grille, grille_sauvee, sizeof(grille));

    if (n > 1)
        qsort(*liste, (size_t)n, sizeof(Partie), comparer_recent);
    return n;
}

/* ========== Selection ========== */

/* Message d'erreur laisse a l'ecran 2 secondes avant le retour au menu
 * (sinon le menu efface l'ecran immediatement). */
static void message_pause(const char *msg)
{
    afficher_message_compte_a_rebours(msg, 2);
}

int select_partie(Partie *selection)
{
    Partie *liste;
    int ignorees;
    int nb = charger_toutes(&liste, &ignorees);

    if (nb < 0)
    {
        message_pause(ROUGE "Mémoire insuffisante." RESET);
        return -1;
    }
    if (nb == 0)
    {
        message_pause(ROUGE "Aucune partie à revoir." RESET);
        return -1;
    }

    for (int i = 0; i < nb; i++)
        afficher_entry(&liste[i], i + 1);
    if (ignorees > 0)
        printf(ROUGE "\n%d sauvegarde(s) illisible(s) ignorée(s).\n" RESET, ignorees);

    char invite[96];
    int choix;
    snprintf(invite, sizeof(invite),
             "\nSélectionnez une partie à revoir (1-%d, 0 pour revenir au menu) : ", nb);

    if (!lire_int(invite, &choix) || choix < 0 || choix > nb)
    {
        free(liste);
        message_pause(ROUGE "Choix invalide." RESET);
        return -1;
    }
    if (choix == 0)
    {
        free(liste);
        return -1;
    }

    *selection = liste[choix - 1];
    free(liste);
    return 0;
}

/* ========== Revisualisation pas a pas ========== */

static void poser_coup(const Partie *p, int i)
{
    Coup c = p->coups[i];
    grille[c.ligne - 1][c.colonne - 1] = (c.joueur == 1) ? p->j1 : p->j2;
}

static void retirer_coup(const Partie *p, int i)
{
    Coup c = p->coups[i];
    grille[c.ligne - 1][c.colonne - 1] = ' ';
}

/* Relance la partie dans son mode d'origine. */
static void relancer_partie(Partie *p)
{
    if (strcmp(p->mode, "ordi") == 0)
        partie_contre_ia(p, 1);
    else if (strcmp(p->mode, "ia_mid") == 0)
        partie_contre_ia(p, 2);
    else
        deux_joueurs(p);
}

/* Redessine l'ecran complet. Le message d'info est affiche APRES l'effacement,
 * sinon il disparaitrait avant d'etre lu. */
static void afficher_etape(const Partie *p, int etape, const char *info)
{
    printf(EFFACER_ECRAN);
    afficher_logo("Revisualisation");
    afficher_grille_sans_clear();

    printf("Etape %d/%d", etape, p->nb_coups);
    if (etape > 0)
        printf(" - dernier coup : joueur %d en (ligne %d, colonne %d)",
               p->coups[etape - 1].joueur,
               p->coups[etape - 1].ligne,
               p->coups[etape - 1].colonne);
    printf("\n");

    if (etape == p->nb_coups)
        printf("Résultat : %s\n", libelle_etat(p));
    if (info != NULL)
        printf("%s\n", info);

    printf("\n[Entrée/N] Coup suivant"
           "\n[P] Coup précédent"
           "\n[R] Reprendre à cette étape"
           "\n[Q] Quitter"
           "\nVotre choix : ");
}

/* Lit une commande : premier caractere non blanc de la ligne,
 * ou 'N' si la ligne est vide (simple Entree).
 * Retourne 0 si l'entree est terminee. */
static int lire_commande(char *cmd)
{
    char buf[64];

    if (fgets(buf, sizeof(buf), stdin) == NULL)
        return 0;

    /* Ligne trop longue : on jette le reste pour ne pas polluer la saisie suivante */
    if (strchr(buf, '\n') == NULL)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }

    *cmd = 'N';
    for (const char *s = buf; *s != '\0'; s++)
    {
        if (*s != ' ' && *s != '\t' && *s != '\n' && *s != '\r')
        {
            *cmd = *s;
            break;
        }
    }
    return 1;
}

/* Reprend la partie p apres 'etape' coups. La grille globale doit deja
 * contenir l'etat de cette etape.
 * La reprise a sa propre sauvegarde (nouvel id) : l'originale reste intacte.
 * Retourne : 1 = partie jouee (on quitte la revisualisation),
 *            0 = reprise impossible (*info explique pourquoi). */
static int reprendre_a_l_etape(const Partie *p, int etape, const char **info)
{
    Partie reprise = *p;

    reprise.nb_coups = etape;
    reprise.etat = (etape == 0)
                       ? 3
                       : verifier_reussite(grille, p->coups[etape - 1].joueur, etape);

    if (reprise.etat != 3)
    {
        *info = ROUGE "Partie déjà terminée à cette étape : reprise impossible." RESET;
        return 0;
    }

    if (generer_id(reprise.id, sizeof(reprise.id)) != 0 || sauvegarder_partie(&reprise) != 0)
    {
        reprise.id[0] = '\0'; /* pas d'id = pas de sauvegarde */
        message_pause(ROUGE "Sauvegarde impossible : la reprise ne sera pas enregistrée." RESET);
    }

    printf(EFFACER_ECRAN);
    afficher_logo("Reprise de la partie");
    afficher_grille_sans_clear();
    relancer_partie(&reprise);
    return 1;
}

int review_byStep(const Partie *p)
{
    int etape = 0;
    const char *info = NULL;
    char cmd;

    initialiser_grille();

    while (1)
    {
        afficher_etape(p, etape, info);
        info = NULL;

        if (!lire_commande(&cmd))
            return -1;

        switch (toupper((unsigned char)cmd))
        {
        case 'N':
            if (etape < p->nb_coups)
                poser_coup(p, etape++);
            else
                info = JAUNE "Vous êtes à la dernière étape." RESET;
            break;

        case 'P':
            if (etape > 0)
                retirer_coup(p, --etape);
            else
                info = JAUNE "Vous êtes à la première étape." RESET;
            break;

        case 'R':
            if (reprendre_a_l_etape(p, etape, &info))
                return 0;
            break;

        case 'Q':
            return 0;

        default:
            info = ROUGE "Choix invalide. Veuillez réessayer." RESET;
            break;
        }
    }
}
