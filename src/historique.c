#include <historique.h>
#include <stddef.h>

void initialiserHistorique(Historique *h){
    if (h == NULL){
        return;
    }
    h->nb = 0;
}

bool ajouterSaisie(Historique *h, Saisie s){
    if (h == NULL || h->nb >= MAX_SAISIES){
        return false;
    }
    h->saisies[h->nb] = s;
    h->nb++;
    return true;
}

bool derniereSaisie(const Historique *h, Saisie *s){
    if (h == NULL || s == NULL || h->nb <= 0){
        return false;
    }
    *s = h->saisies[h->nb - 1];
    return true;
}

bool retirerDerniereSaisie(Historique *h){
    if (h == NULL || h->nb <= 0){
        return false;
    }
    h->nb--;
    return true;
}