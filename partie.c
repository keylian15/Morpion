#include "partie.h"
#include "grille.h"
#include "mode_2j.h"
#include "mode_IA.h"
#include "sauvegarde.h"
#include <stdio.h>
#include <string.h>

/* Initialise une nouvelle partie et cree son fichier de sauvegarde.
 * Retourne : 0 = ok, -1 = erreur (id impossible, dossier ou fichier non cree)
 */
int initialiser_partie(Partie *p, const char *mode,
                       const Personnalisation *perso) {
  // Etape 1 : Initialiser la structure Partie
  memset(p, 0, sizeof(*p)); /* nb_coups = 0, coups[] et id a zero */
  p->etat = 3;
  p->personnalisation = *perso;
  snprintf(p->mode, sizeof(p->mode), "%s", mode);

  // Etape 2 : Initialiser la grille
  initialiser_grille();

  // Etape 3 : Créer un identifiant unique pour la partie
  if (generer_id(p->id, sizeof(p->id)) != 0) {
    p->id[0] = '\0'; /* pas d'id = pas de sauvegarde */
    return -1;
  }

  // Etape 4 : Sauvegarder la partie
  return sauvegarder_partie(p);
}

/* Relance la partie dans son mode d'origine. */
void relancer_partie(Partie *p) {
  if (strcmp(p->mode, "ordi") == 0)
    partie_contre_ia(p, 1);
  else if (strcmp(p->mode, "ia_mid") == 0)
    partie_contre_ia(p, 2);
  else if (strcmp(p->mode, "ia_dif") == 0)
    partie_contre_ia(p, 3);
  else if (strcmp(p->mode, "ia_exp") == 0)
    partie_contre_ia(p, 4);
  else
    deux_joueurs(p);
}