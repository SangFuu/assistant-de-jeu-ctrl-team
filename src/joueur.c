#include <joueur.h>
#include <stdio.h>
#include <string.h>

void initialiserJoueur(Joueur *j, const char *nom, int score_depart){
    int taille = TAILLE_NOM - 1;

    strncpy(j->nom, nom, taille);
    j->nom[taille] = '\0';
    j->score = score_depart;
    j->elimine = false;
}