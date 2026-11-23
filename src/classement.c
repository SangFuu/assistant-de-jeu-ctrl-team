#include <stdbool.h>

#include <classement.h>
#include <partie.h>

static bool estDevant(const Partie *p, int a, int b) {
    if (p->regle.plus_haut_gagne) {
        return p->joueurs[a].score > p->joueurs[b].score;
    }
    else {
        return p->joueurs[a].score < p->joueurs[b].score;
    }
}

void classer(const Partie *p, int ordre[], int rangs[]) {
    int nb_jr = p->nb_joueurs;

    for (int i = 0; i < nb_jr; i++) {
        ordre[i] = i;
    }

    //tri par insertion
    for (int i = 1; i < nb_jr; i++) {
        int cle = ordre[i];
        int j = i-1;
        while (j >= 0 && estDevant(p, cle, ordre[j])) {
            ordre[j+1] = ordre[j];
            j--;
        }
        ordre[j+1] = cle;
    }
    //gestion de l'egalite
    for (int i = 0; i < nb_jr; i++) {
        if (i > 0 && p->joueurs[ordre[i]].score == p->joueurs[ordre[i-1]].score) {
            rangs[i] = rangs[i-1];
        }
        else {
            rangs[i] = i+1;
        }
    }
}
