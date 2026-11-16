#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include <regle.h>



bool appliquerSaisie(const Regle *r, int score_actuel, int valeur, int *nouveau_score) {
    int candidat = score_actuel + valeur;

    // cible exacte : on refuse si ça dépasse
    if (r->cible_exacte && candidat > r->cible) {
        return false;
    }

    *nouveau_score = candidat;
    return true;
}