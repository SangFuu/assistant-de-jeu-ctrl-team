#include <classement.h>

static bool estDevant(const Partie *p, int a, int b) {
    if (p->regle.plus_haut_gagne) {
        return p->joueur[a].score > p->joueur[b].score;
    }
    else {
        return p->joueur[a].score < p->joueur[b].score;
    }
}
