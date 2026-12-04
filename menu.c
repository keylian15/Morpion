#include <stdio.h>
#include "couleurs.h"
#include "utils.h"
#include "jeu.h"
#include "grille.h"
#include "mode_2j.h"
#include "partie.h"
#include "sauvegarde.h"
#include "victoire.h"
#include "mode_IA.h"
#include "stat.h"
#include <string.h>
#include <unistd.h>
#include "historique.h"
void help_and_rules(void)
{
    printf(EFFACER_ECRAN EFFACER_HISTORIQUE "\n");
    afficher_logo("AIDE");

    /* ---------- Aide ---------- */
    printf(GRAS JAUNE "  [ AIDE ]" RESET "\n");
    printf("  " VERT_CLAIR "•" RESET " Les saisies se font entre " GRAS VERT_CLAIR "1" RESET " et " GRAS VERT_CLAIR "3" RESET ".\n");
    printf("  " MAGENTA_CLAIR "•" RESET " Personnalisation " GRAS MAGENTA_CLAIR "5" RESET " du menu : " GRAS "couleurs" RESET " et " GRAS "symboles" RESET ".\n");
    printf("  " ROUGE_CLAIR "•" RESET " Tape " GRAS ROUGE_CLAIR "7" RESET " pour " GRAS "quitter" RESET " la partie.\n\n");

    /* ---------- Modes de jeu ---------- */
    printf(GRAS JAUNE "  [ MODES DE JEU ]" RESET "\n");
    printf("  " VERT_CLAIR "•" RESET " " GRAS "1 vs 1" RESET "   : deux joueurs s'affrontent.\n");
    printf("  " VERT_CLAIR "•" RESET " " GRAS "1 vs Ordi" RESET " : tu affrontes l'ordinateur.\n\n");

    /* ---------- Règles ---------- */
    printf(GRAS JAUNE "  [ RÈGLES ]" RESET "\n");
    printf("  " CYAN_CLAIR "1." RESET " Le jeu se joue sur une grille de " GRAS "3x3" RESET ".\n");
    printf("  " CYAN_CLAIR "2." RESET " Chaque joueur a un symbole (par défaut " GRAS ROUGE_CLAIR "X" RESET " et " GRAS BLEU_CLAIR "O" RESET ").\n");
    printf("  " CYAN_CLAIR "3." RESET " Chacun son tour, on place son symbole dans une case " GRAS "vide" RESET ".\n");
    printf("  " CYAN_CLAIR "4." RESET " Le premier qui aligne " GRAS "3 symboles" RESET " gagne : en " GRAS "ligne" RESET ",\n");
    printf("     en " GRAS "colonne" RESET " ou en " GRAS "diagonale" RESET ".\n");
    printf("  " CYAN_CLAIR "5." RESET " Si la grille est pleine sans alignement : " GRAS JAUNE_CLAIR "match nul" RESET ".\n\n");

    printf(FAIBLE GRIS "  ────────────────────────────────────────────" RESET "\n");
    afficher_message_compte_a_rebours(ITALIQUE GRIS "  Bonne partie !" RESET, 60);
}

/* Affiche le menu principal et gère les choix de l'utilisateur */
void afficher_menu(void)
{
    int choix = 0;
    const char *message =
        "  " GRAS CYAN "1." RESET " Nouvelle partie\n"
        "  " GRAS CYAN "2." RESET " Charger une partie sauvegardée\n"
        "  " GRAS CYAN "3." RESET " Re-visualiser une partie terminée\n"
        "  " GRAS CYAN "4." RESET " Statistiques\n"
        "  " GRAS CYAN "5." RESET " Options et personnalisation\n"
        "  " GRAS CYAN "6." RESET " Aide et règles\n"
        "  " GRAS CYAN "7." RESET " Quitter " FAIBLE GRIS "(valable à tout moment)" RESET "\n\n" GRAS CYAN "Choix : " RESET;

    while (choix != 7)
    {
        printf(EFFACER_ECRAN EFFACER_HISTORIQUE "\n");
        afficher_logo("");

        if (!lire_int(message, &choix)) // Lire le choix de l'utilisateur
        {
            if (feof(stdin)) // Fin d'entree, ctrl+D ou ctrl+Z
                break;
            afficher_message_compte_a_rebours(ROUGE "\nChoix invalide. Veuillez réessayer.\n" RESET, 2);
            choix = 0;
            continue;
        }

        switch (choix)
        {
        case 1:
        {
            printf(EFFACER_ECRAN EFFACER_HISTORIQUE);
            afficher_logo("Nouvelle partie");

            /* Le joueur choisit entre le mode deux joueurs et le mode IA. */
            int mode_choisi = 0;
            printf("  " GRAS CYAN "1." RESET " Deux joueurs\n");
            printf("  " GRAS CYAN "2." RESET " Contre l'IA facile\n");
            printf("  " GRAS CYAN "3." RESET " Contre l'IA moyenne\n");

            if (!lire_int("Mode : ", &mode_choisi))
                break;

            Partie p;
            if (mode_choisi == 1)
            {
                if (initialiser_partie(&p, 'X', 'O', "2j") != 0)
                    printf(ROUGE "Attention : sauvegarde impossible, la partie ne sera pas enregistrée.\n" RESET);
                afficher_grille();
                deux_joueurs(&p);
            }
            else if (mode_choisi == 2)
            {
                /* Initialise une partie sauvegardee en mode contre l'IA. */
                if (initialiser_partie(&p, 'X', 'O', "ordi") != 0)
                    printf(ROUGE "Attention : sauvegarde impossible, la partie ne sera pas enregistrée.\n" RESET);
                afficher_grille();
                partie_contre_ia(&p, 1);
            }
            else if (mode_choisi == 3)
            {
                if (initialiser_partie(&p, 'X', 'O', "ia_mid") != 0)
                    printf(ROUGE "Attention : sauvegarde impossible, la partie ne sera pas enregistrée.\n" RESET);
                afficher_grille();
                partie_contre_ia(&p, 2);
            }
            else if (mode_choisi == 7)
            {
                quitter_jeu();
            }
            else
            {
                printf(ROUGE "\nMode invalide.\n\n" RESET);
            }
            break;
        }
        case 2:
        {
            printf(EFFACER_ECRAN EFFACER_HISTORIQUE);
            afficher_logo("Chargement dernière partie");
            Partie p;
            int r = charger_partie(NULL, &p);

            if (r == CHARGER_ABSENT)
                printf(ROUGE "Aucune partie sauvegardée.\n" RESET);
            else if (r == CHARGER_CORROMPU)
                printf(ROUGE "Sauvegarde illisible ou corrompue.\n" RESET);
            else
            {
                afficher_grille_sans_clear();
                if (p.etat == 3)
                {
                    if (strcmp(p.mode, "ordi") == 0)
                        partie_contre_ia(&p, 1);
                    else if (strcmp(p.mode, "ia_mid") == 0)
                        partie_contre_ia(&p, 2);
                    else
                        deux_joueurs(&p);
                }
                else
                    afficher_resultat(p.etat); /* partie finie : on affiche seulement */
            }
            break;
        }
        case 3:
        {
            printf(EFFACER_ECRAN EFFACER_HISTORIQUE);
            afficher_logo("Affichage historique des parties");  
            Partie selection;
            if(select_partie(&selection)==0)
            {
                printf(EFFACER_ECRAN EFFACER_HISTORIQUE);
                afficher_logo("");
                review_byStep(&selection);
            }


            printf("Re-visualisation d'une partie terminée...\n");
            break;
        }
        case 4:
            afficher_statistiques_joueurs();
            afficher_message_compte_a_rebours("Chargement des statistiques...", 6000);
            break;
        case 5:
            printf("Accès aux options et personnalisation...\n");
            break;
        case 6:
            help_and_rules();
            break;
        case 7:
            quitter_jeu();
            break;
        default:
            afficher_message_compte_a_rebours(ROUGE "\nChoix invalide. Veuillez réessayer.\n" RESET, 2);
            break;
        }
    }
}
