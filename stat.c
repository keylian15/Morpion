#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

#include "couleurs.h"
#include "grille.h"
#include "sauvegarde.h"
#include "stat.h"
#include "utils.h"

#define DOSSIER_SAVES "saves"

typedef struct {
  int parties;
  int victoires_j1;
  int victoires_j2;
  int matchs_nuls;
} StatistiquesMode;

static void ajouter_resultat(StatistiquesMode *stats, int etat) {
  stats->parties++;
  if (etat == 1)
    stats->victoires_j1++;
  else if (etat == 2)
    stats->victoires_j2++;
  else if (etat == 0)
    stats->matchs_nuls++;
}

static void afficher_statistiques_mode(const char *titre,
                                       const StatistiquesMode *stats,
                                       const char *nom_j1, const char *nom_j2) {
  printf(GRAS CYAN "%s" RESET "\n", titre);
  printf("  Parties terminées : %d\n", stats->parties);
  printf("  %s : %d victoire(s), %d défaite(s), %d nul(s)\n", nom_j1,
         stats->victoires_j1, stats->victoires_j2, stats->matchs_nuls);
  printf("  %s : %d victoire(s), %d défaite(s), %d nul(s)\n\n", nom_j2,
         stats->victoires_j2, stats->victoires_j1, stats->matchs_nuls);
}

void afficher_statistiques_joueurs(void) {
  DIR *d = opendir(DOSSIER_SAVES);
  StatistiquesMode deux_joueurs = {0, 0, 0, 0};
  StatistiquesMode ia_facile = {0, 0, 0, 0};
  StatistiquesMode ia_moyenne = {0, 0, 0, 0};
  StatistiquesMode ia_difficile = {0, 0, 0, 0};
  StatistiquesMode ia_expert = {0, 0, 0, 0};
  const struct dirent *entree;
  char grille_precedente[TAILLE_GRILLE][TAILLE_GRILLE];
  int fichiers_ignores = 0;

  afficher_logo("Statistiques des joueurs");

  if (d == NULL) {
    if (errno == ENOENT)
      printf("Aucune partie sauvegardée pour le moment.\n");
    else
      perror("Impossible de lire le dossier saves");
    return;
  }

  memcpy(grille_precedente, grille, sizeof(grille));

  while ((entree = readdir(d)) != NULL) {
    size_t longueur = strlen(entree->d_name);
    char id[32];
    Partie partie;
    int resultat;

    if (longueur <= 4 || strcmp(entree->d_name + longueur - 4, ".txt") != 0)
      continue;

    longueur -= 4;
    if (longueur >= sizeof(id)) {
      fichiers_ignores++;
      continue;
    }

    memcpy(id, entree->d_name, longueur);
    id[longueur] = '\0';

    resultat = charger_partie(id, &partie);
    if (resultat != CHARGER_OK) {
      fichiers_ignores++;
      continue;
    }
    if (partie.etat == 3)
      continue;

    if (strcmp(partie.mode, "2j") == 0)
      ajouter_resultat(&deux_joueurs, partie.etat);
    else if (strcmp(partie.mode, "ordi") == 0)
      ajouter_resultat(&ia_facile, partie.etat);
    else if (strcmp(partie.mode, "ia_mid") == 0)
      ajouter_resultat(&ia_moyenne, partie.etat);
    else if (strcmp(partie.mode, "ia_dif") == 0)
      ajouter_resultat(&ia_difficile, partie.etat);
    else if (strcmp(partie.mode, "ia_exp") == 0)
      ajouter_resultat(&ia_expert, partie.etat);
    else
      fichiers_ignores++;
  }
  closedir(d);
  memcpy(grille, grille_precedente, sizeof(grille));

  if (deux_joueurs.parties == 0 && ia_facile.parties == 0 &&
      ia_moyenne.parties == 0 && ia_difficile.parties == 0 &&
      ia_expert.parties == 0)
    printf("Aucune partie terminée dans les sauvegardes.\n\n");

  afficher_statistiques_mode("Parties entre deux joueurs", &deux_joueurs,
                             "Joueur 1", "Joueur 2");
  afficher_statistiques_mode("Parties contre l'IA facile", &ia_facile, "Joueur",
                             "IA");
  afficher_statistiques_mode("Parties contre l'IA moyenne", &ia_moyenne,
                             "Joueur", "IA");
  afficher_statistiques_mode("Parties contre l'IA difficile", &ia_difficile,
                             "Joueur", "IA");
  afficher_statistiques_mode("Parties contre l'IA expert", &ia_expert, "Joueur",
                             "IA");

  if (fichiers_ignores > 0)
    printf(ROUGE "Attention : %d sauvegarde(s) invalide(s) ou inconnue(s) "
                 "ignorée(s).\n" RESET,
           fichiers_ignores);
}
