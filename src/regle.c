#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include "regle.h"



bool appliquerSaisie(const Regle *r, int score_actuel, int valeur, int *nouveau_score) {
    int candidat = score_actuel + valeur;

    // cible exacte : on refuse si ça dépasse
    if (r->cible_exacte && candidat > r->cible) {
        return false;
    }

    *nouveau_score = candidat;
    return true;
}

bool estElimine(const Regle *r, int score) {
    // un joueur est elimine seulement si la regle le prevoit
    // et que son score est tombe a 0 ou moins
    return r->elimination_a_zero && score <= 0;
}

bool regleValide(const Regle *r) {
    if (r->cible < 0 || r->nb_manches < 0 || r->score_depart < 0) {
        return false;
    }
    if (r->nb_categories < 1 || r->nb_categories > MAX_CATEGORIES) {
        return false;
    }
    // une cible exacte sans cible n'a pas de sens
    if (r->cible_exacte && r->cible == 0) {
        return false;
    }
    return true;
}

// ordre des champs : cible, cible_exacte, sens, nb_manches,
//                    score_depart, elimination_a_zero, nb_categories
const Regle REGLE_BLACKJACK    = {21,   true,  VICTOIRE_MAX, 0, 0,  false, 1};
const Regle REGLE_BATAILLE     = {0,    false, VICTOIRE_MAX, 0, 26, true,  1};
const Regle REGLE_UNO          = {500,  false, VICTOIRE_MAX, 0, 0,  false, 1};
const Regle REGLE_MILLE_BORNES = {1000, true,  VICTOIRE_MAX, 0, 0,  false, 1};
const Regle REGLE_DOMINO       = {100,  false, VICTOIRE_MIN, 0, 0,  false, 1};
const Regle REGLE_SEVEN_WONDERS= {0,    false, VICTOIRE_MAX, 3, 0,  false, 7};
const Regle REGLE_DOBBLE       = {0,    false, VICTOIRE_MAX, 5, 0,  false, 1};
