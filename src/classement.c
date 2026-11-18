#include <classement.h>

static bool estDevant(const Partie *p, int a, int b) {
    if (p->regle.plus_haut_gagne) {
        return p->joueur[a].score > p->joueur[b].score;
    }
    else {
        return p->joueur[a].score < p->joueur[b].score;
    }
}

void classer(const Partie *p, int ordre[], int rangs[]) {
    int nb_jr = p->nb_joueurs;

    for (int i = 0; i < nb_jr; i++) {
        ordre[i] = i;
    }

    for (int i = 1; i < nb_jr; i++) {
        int cle = ordre[i];
        int j = i-1;
        while (j >= 0 && estDevant(p, cle, ordre[j])) {
            ordre[j+1] = ordre[j];
            j--;
        }
        ordre[j+1] = cle;
    }
}
