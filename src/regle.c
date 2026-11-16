#include <stdbool.h>
#include "regle.h"

bool appliquerSaisie(const Regle *r, int score_actuel, int valeur, int *nouveau_score) {
    // la valeur saisie doit etre dans les bornes de saisie
    if (r->saisie_min.active && valeur < r->saisie_min.valeur) {
        return false;
    }
    if (r->saisie_max.active && valeur > r->saisie_max.valeur) {
        return false;
    }

    int candidat = score_actuel + valeur;

    // plafond
    if (r->score_max.active && candidat > r->score_max.valeur) {
        if (r->si_depasse == DEPASSEMENT_REFUSE) {
            return false;
        }
        if (r->si_depasse == DEPASSEMENT_PLAFONNE) {
            candidat = r->score_max.valeur;
        }
    }

    // plancher
    if (r->score_min.active && candidat < r->score_min.valeur) {
        if (r->si_depasse == DEPASSEMENT_REFUSE) {
            return false;
        }
        if (r->si_depasse == DEPASSEMENT_PLAFONNE) {
            candidat = r->score_min.valeur;
        }
    }

    *nouveau_score = candidat;
    return true;
}

bool estElimine(const Regle *r, int score) {
    return r->seuil_elimination.active && score <= r->seuil_elimination.valeur;
}

bool cibleAtteinte(const Regle *r, int score) {
    if (!r->cible.active) {
        return false;
    }
    // si la cible est au dessus du score de depart on monte vers elle, sinon on descend
    if (r->cible.valeur >= r->score_depart) {
        return score >= r->cible.valeur;
    }
    return score <= r->cible.valeur;
}

bool regleValide(const Regle *r) {
    if (r->nb_categories < 1) {
        return false;
    }
    if (r->nb_manches.active && r->nb_manches.valeur < 1) {
        return false;
    }
    if (r->saisie_min.active && r->saisie_max.active
            && r->saisie_min.valeur > r->saisie_max.valeur) {
        return false;
    }
    if (r->score_min.active && r->score_max.active
            && r->score_min.valeur > r->score_max.valeur) {
        return false;
    }
    return true;
}

// reglages d'exemple : les champs non precises sont a 0, donc sans borne
const Regle REGLE_BLACKJACK = {
    .score_max = {true, 21}, .si_depasse = DEPASSEMENT_REFUSE,
    .cible = {true, 21}, .plus_haut_gagne = true, .nb_categories = 1
};
const Regle REGLE_BATAILLE = {
    .score_depart = 26, .seuil_elimination = {true, 0},
    .plus_haut_gagne = true, .nb_categories = 1
};
const Regle REGLE_UNO = {
    .cible = {true, 500}, .plus_haut_gagne = true, .nb_categories = 1
};
const Regle REGLE_MILLE_BORNES = {
    .score_max = {true, 1000}, .si_depasse = DEPASSEMENT_REFUSE,
    .cible = {true, 1000}, .plus_haut_gagne = true, .nb_categories = 1
};
const Regle REGLE_DOMINO = {
    .cible = {true, 100}, .plus_haut_gagne = false, .nb_categories = 1
};
const Regle REGLE_SEVEN_WONDERS = {
    .nb_manches = {true, 3}, .plus_haut_gagne = true, .nb_categories = 7
};
const Regle REGLE_DOBBLE = {
    .nb_manches = {true, 5}, .plus_haut_gagne = true, .nb_categories = 1
};
