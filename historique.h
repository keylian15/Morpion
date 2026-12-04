#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include "partie.h"
#include <stdio.h>


//fonction affichant l'historique des parties sauvegardées, terminées et non terminées, 
int select_partie(Partie *selection);
int review_history(Partie partie[], int max_parties);
// afficher le partie etape par etape, avec possibilité de re-visualiser les parties terminées 
int review_byStep(const Partie *p);

//most of the functions are defined, this will merely consist of me reading the existing folder and displaying the results

//definir chemin d'historique, pour convenance il est différent de saves

static void afficher_entry(const Partie *p, int numero);
#endif