#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#include "historique.h"
#include "grille.h"
#include "mode_2j.h"
#include "mode_IA.h"
#include "sauvegarde.h"
#include "utils.h"
#include "victoire.h"
#include "couleurs.h"

#define DOSSIER_SAVES "saves"

void afficher_entry(const Partie *p, int numero)
{
    printf(" " GRAS CYAN " Partie N° %d " RESET
        "| %-22s | Joueur 1 '%c' | Joueur 2 '%c' | %s\n",
        numero,
        strcmp(p->mode, "ordi") == 0 ? "Contre l'IA facile" :
        strcmp(p->mode, "ia_mid") == 0 ? "Contre l'IA moyenne" :
        "Deux joueurs",
        p->j1,
        p->j2,
        (p->etat == 0) ? " " ROUGE "Match nul" RESET :
        (p->etat == 1) ? " " VERT "Victoire Joueur 1" RESET :
        (p->etat == 2) ? " " VERT "Victoire Joueur 2" RESET :
        " " JAUNE "En cours" RESET);
    
}
int review_history(Partie partie[],int max_parties)
{
    //i need to display a list of all the saved games, and then allow the user to select one to review
    DIR *d = opendir(DOSSIER_SAVES);
    if (d == NULL)
    {
        printf("Aucune partie sauvegardée.\n");
        return -1;
    }

    struct dirent *e; //struct for directory entries

    int i = 0;
    while((e= readdir(d)) != NULL)
    {
        //we need to filter out the files that are not .txt files
        if (i >= max_parties) break;
        if (strstr(e->d_name, ".txt") != NULL)
        {
            char filename[256];
            char id[32];
            snprintf(filename, sizeof(filename), "%s/%s", DOSSIER_SAVES, e->d_name);

            strcpy(id, e->d_name);

            id[strlen(id) - 4] = '\0';

            int r = charger_partie(id, &partie[i]);
            if (r == CHARGER_OK)
            {
                afficher_entry(&partie[i], i + 1);
                i++;
            }
            else if (r == CHARGER_ABSENT)
            {
                printf("Erreur : fichier %s absent.\n", e->d_name);
            }
            else if (r == CHARGER_CORROMPU)
            {
                printf("Erreur : fichier %s corrompu.\n", e->d_name);
            }
        }
    }
    closedir(d);
    return i;
}

int select_partie(Partie *selection)
{
    Partie parties[100];
    int nb_parties = review_history(parties, 100);

    if (nb_parties <= 0)
    {
        printf("Aucune partie à sélectionner.\n");
        return -1;
    }
    int choix;
    printf("Sélectionnez une partie à revoir (1-%d) ou (0 pour quitter) : ", nb_parties);
    scanf("%d", &choix);
    if(choix < 0 || choix > nb_parties)
    {
        printf("Choix invalide.\n");
        return -1;
    }
    else if (choix == 0)
    {
        printf("on quitte la selection de partie\n");
        return -1;
    }
    *selection = parties[choix - 1];

    return 0;

}

//not gonna lie, it needs some clean up, could be seperated into two functions



int review_byStep(const Partie *p)
{

    int etape = 0;
    char choix;
    initialiser_grille();
    afficher_grille_sans_clear();

    while (1)
    {
        //affichage de grille avec les coups joués jusqu'à l'étape actuelle

        printf("Etape %d/%d\n", etape, p->nb_coups);

        // Affichage des options pour l'utilisateur
        printf("Appuyez sur Entrée pour passer à l'étape suivante...\n");
        printf("\n[N] Coup suivant");
        printf("\n[P] Coup precedent");
        printf("\n[R] Reprendre a cette etape");
        printf("\n[Q] Quitter");
        printf("\nVotre choix : ");

        if (scanf(" %c", &choix) != 1) return -1;


        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF);

        //pour avancer:
        if(choix == 'N' || choix == 'n')
        {
            if (etape < p->nb_coups)
                {
                    Coup c = p->coups[etape];

                    grille[c.ligne - 1][c.colonne - 1] =
                        (c.joueur == 1) ? p->j1 : p->j2;
                    
                    etape++;

                }
            else printf("Vous êtes à la dernière étape.\n"); //si on est à la dernière étape, on ne peut pas avancer
        }
        //pour reculer:
        else if(choix == 'P' || choix == 'p')
        {
            if (etape > 0)
            {
                etape--;
                Coup c = p->coups[etape];

                grille[c.ligne - 1][c.colonne - 1] = ' '; //on efface le coup joué à cette étape
                
            }
            else printf("Vous êtes à la première étape.\n"); //si on est à la première étape, on ne peut pas reculer
        }

        //pour reprendre la partie à cette étape:
            //on met à jour l'état de la partie en fonction de l'étape sélectionnée
            //si on est à l'étape 0, la partie est encore en cours, sinon on vérifie si la partie est terminée ou non
            //si l'état de la partie est 3, donc on peut reprendre à cette étape
            //sinon, on affiche un message pour dire que la partie est déjà terminée à cette étape,
            
        else if(choix == 'R' || choix == 'r')
        {
            printf("Reprise de la partie après %d coup(s)...\n", etape);

            printf(EFFACER_ECRAN EFFACER_HISTORIQUE);
            afficher_logo("");
            afficher_grille_sans_clear();
            
            Partie reprise = *p; //on copie la partie originale pour ne pas la modifier directement
            reprise.nb_coups=etape; //on met à jour le nombre de coups joués pour ne pas inclure les coups suivants

            if (etape == 0)
            {
                reprise.etat = 3;
            }
            else
            {
                reprise.etat = verifier_reussite(
                    grille,
                    reprise.coups[etape - 1].joueur,
                    etape
                );
            }

            if (reprise.etat != 3)
            {
                printf("La partie est déjà terminée à cette étape.\n");
                continue;
            }
            //traiter le mode de jeu pour reprendre la partie à cette étape

            if (strcmp(reprise.mode, "ordi") == 0)
                partie_contre_ia(&reprise, 1);
            else if (strcmp(reprise.mode, "ia_mid") == 0)
                partie_contre_ia(&reprise, 2);
            else
                deux_joueurs(&reprise);

            break;
        }
        else if(choix == 'Q' || choix == 'q')
        {
            printf("Fin de la re-visualisation.\n");
            return 0;
        }
        else
        {
            printf("Choix invalide. Veuillez réessayer.\n");
        }
        printf("\033[J");
        afficher_grille();
    }
    return 0;

}

