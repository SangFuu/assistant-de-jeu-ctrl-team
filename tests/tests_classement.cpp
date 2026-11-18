#include <gtest/gtest.h>
extern "C" {
#include <classement.h>
}

static void remplir(Partie *p, const int scores[], int nbr_jrs, bool plus_haut) {
    *p = Partie{};                      // tout à zéro
    p->regle.plus_haut_gagne = plus_haut;
    p->nb_joueurs = nbr_jrs;
    for (int i = 0; i < nbr_jrs; i++)
        p->joueurs[i].score = scores[i];
}


