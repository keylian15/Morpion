#include "couleurs.h"
#include "grille.h"
#include "historique.h"
#include "mode_2j.h"
#include "mode_IA.h"
#include "partie.h"
#include "sauvegarde.h"
#include "stat.h"
#include "utils.h"
#include "victoire.h"
#include <stdio.h>
#include <string.h>

void help_and_rules(void) {
  afficher_logo("AIDE");

  /* ---------- Aide ---------- */
  printf(GRAS JAUNE "  [ AIDE ]" RESET "\n");
  printf("  " VERT_CLAIR "•" RESET " Les saisies se font entre " GRAS VERT_CLAIR
         "1" RESET " et " GRAS VERT_CLAIR "3" RESET " pour la grille.\n");
  printf("  " MAGENTA_CLAIR "•" RESET " Personnalisation " GRAS MAGENTA_CLAIR
         "5" RESET " du menu : " GRAS "couleurs" RESET " et " GRAS
         "symboles" RESET ".\n");
  printf("  " ROUGE_CLAIR "•" RESET " Tape " GRAS ROUGE_CLAIR "7" RESET
         " pour " GRAS "quitter" RESET " le jeu.\n\n");

  /* ---------- Modes de jeu ---------- */
  printf(GRAS JAUNE "  [ MODES DE JEU ]" RESET "\n");
  printf("  " VERT_CLAIR "•" RESET " " GRAS "1 vs 1" RESET
         "   : deux joueurs s'affrontent.\n");
  printf("  " VERT_CLAIR "•" RESET " " GRAS "1 vs Ordi" RESET
         " : tu affrontes l'ordinateur (différents niveaux possibles).\n\n");

  /* ---------- Règles ---------- */
  printf(GRAS JAUNE "  [ RÈGLES ]" RESET "\n");
  printf("  " CYAN_CLAIR "1." RESET " Le jeu se joue sur une grille de " GRAS
         "3x3" RESET ".\n");
  printf("  " CYAN_CLAIR "2." RESET
         " Chaque joueur a un symbole (par défaut " GRAS ROUGE_CLAIR "X" RESET
         " et " GRAS BLEU_CLAIR "O" RESET ").\n");
  printf("  " CYAN_CLAIR "3." RESET
         " Chacun son tour, on place son symbole dans une case " GRAS
         "vide" RESET ".\n");
  printf("  " CYAN_CLAIR "4." RESET " Le premier qui aligne " GRAS
         "3 symboles" RESET " gagne : en " GRAS "ligne" RESET ",\n");
  printf("     en " GRAS "colonne" RESET " ou en " GRAS "diagonale" RESET
         ".\n");
  printf("  " CYAN_CLAIR "5." RESET
         " Si la grille est pleine sans alignement : " GRAS JAUNE_CLAIR
         "match nul" RESET ".\n\n");

  printf(FAIBLE GRIS "  ────────────────────────────────────────────" RESET
                     "\n");
  afficher_message_compte_a_rebours(ITALIQUE GRIS "  Bonne partie !" RESET, 60);
}

/* Affiche le menu principal et gère les choix de l'utilisateur */
void afficher_menu(void) {
  int choix = 0;
  const char *message =
      "  " GRAS CYAN "1." RESET " Nouvelle partie\n"
      "  " GRAS CYAN "2." RESET " Reprendre la dernière partie\n"
      "  " GRAS CYAN "3." RESET " Charger une partie sauvegardée\n"
      "  " GRAS CYAN "4." RESET " Statistiques\n"
      "  " GRAS CYAN "5." RESET " Options et personnalisation\n"
      "  " GRAS CYAN "6." RESET " Aide et règles\n"
      "  " GRAS CYAN "7." RESET " Quitter " FAIBLE GRIS
      "(valable à tout moment)" RESET "\n\n" GRAS CYAN "Choix : " RESET;

  /* Chargee une seule fois, au lancement */
  Personnalisation perso;
  initialiser_personnalisation(&perso);

  while (1) {
    afficher_logo("");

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
    case 1: { // Nouvelle Partie
      int mode_choisi = 0;

      while (1) {
        afficher_logo("Nouvelle partie");

        /* Le joueur choisit entre le mode deux joueurs et le mode IA. */
        printf("  " GRAS CYAN "1." RESET " Deux joueurs\n");
        printf("  " GRAS CYAN "2." RESET " Contre l'IA facile\n");
        printf("  " GRAS CYAN "3." RESET " Contre l'IA moyenne\n");
        printf("  " GRAS CYAN "4." RESET " Contre l'IA difficile\n");
        printf("  " GRAS CYAN "5." RESET " Contre l'IA expert\n");

        if (!lire_int("Mode : ",
                      &mode_choisi)) // Lire le choix de l'utilisateur
        {
          if (feof(stdin)) // Fin d'entree, ctrl+D ou ctrl+Z
            break;
          afficher_message_compte_a_rebours(
              ROUGE "Choix invalide. Veuillez réessayer." RESET, 2);
          choix = 0;
          continue;
        }
        break;
      }

      Partie p;
      // Verification du choix du mode et initialisation de la partie
      if (mode_choisi >= 1 && mode_choisi <= 5) {
        // Choix du mode de jeu en fonction du choix de l'utilisateur
        const char *mode;
        if (mode_choisi == 1)
          mode = "2j";
        else if (mode_choisi == 2)
          mode = "ordi";
        else if (mode_choisi == 3)
          mode = "ia_mid";
        else if (mode_choisi == 4)
          mode = "ia_dif";
        else
          mode = "ia_exp";

        // On initialise la partie
        if (initialiser_partie(&p, mode, &perso) != 0)
          afficher_message_compte_a_rebours(
              ROUGE "Attention : sauvegarde impossible, la partie ne sera pas "
                    "enregistrée.\n" RESET,
              2);

        afficher_grille(&p.personnalisation);

        if (mode_choisi == 1)
          deux_joueurs(&p);
        else
          partie_contre_ia(&p, mode_choisi - 1);
      } else if (mode_choisi == 7) {
        quitter_jeu();
      }
      break;
    }
    case 2: { // Charger Partie
      Partie p;
      int r = charger_partie(NULL, &p);

      if (r == CHARGER_ABSENT)
        afficher_message_compte_a_rebours(
            ROUGE "Aucune partie sauvegardée." RESET, 2);
      else if (r == CHARGER_CORROMPU)
        afficher_message_compte_a_rebours(
            ROUGE "Sauvegarde illisible ou corrompue." RESET, 2);
      else {
        afficher_logo("Dernière partie");
        afficher_grille_sans_clear(&p.personnalisation);
        if (p.etat == 3)
          relancer_partie(&p);
        else
          afficher_resultat(&p); /* partie finie : on affiche seulement */
      }
      break;
    }
    case 3: { // Historiques des parties
      afficher_logo("Historique des parties");
      Partie selection;
      if (select_partie(&selection) == 0) {
        review_byStep(&selection);
      }
      break;
    }
    case 4: { // Statistiques
      afficher_statistiques_joueurs();
      afficher_message_compte_a_rebours(ITALIQUE GRIS " Belles statistiques !",
                                        60);
      break;
    }
    case 5: { // Options et personnalisation
      afficher_personnalisation(&perso);
      break;
    }
    case 6: { // Aide et règles
      help_and_rules();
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
}
