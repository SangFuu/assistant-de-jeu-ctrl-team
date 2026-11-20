#include <joueur.h>
#include <stdio.h>
#include <string.h>

void initialiserJoueur(Joueur *j, const char *nom, int score_depart){
    int taille = TAILLE_NOM;
    if (strlen(nom) >= taille){
        printf("Attention : Le nom est trop long et sera tronqué.\n");
    }

    strncpy(j->nom, nom, taille - 1);
    j->nom[taille - 1] = '\0';
    j->score = score_depart;
}