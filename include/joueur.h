#include <stdbool.h>

#define TAILLE_NOM 30

#ifndef JOUEUR_H
#define JOUEUR_H

typedef struct {
    char nom[TAILLE_NOM];
    int score;
    bool elimine;
} Joueur;

void initialiserJoueur(Joueur *j, const char *nom, int score_depart);

#endif
