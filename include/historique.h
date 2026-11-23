#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <stdbool.h>

#define MAX_SAISIES 500

typedef struct{
    int indice_joueur;
    int valeur;
    int ancien_score;
    bool ancien_elimine;
}Saisie;

typedef struct{
    Saisie saisies[MAX_SAISIES];
    int nb;
}Historique;

void initialiserHistorique(Historique *h);
bool ajouterSaisie(Historique *h, Saisie S);
bool derniereSaisie(const Historique *h, Saisie *s);
bool retirerDerniereSaisie(Historique *h);

#endif