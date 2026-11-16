#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include <partie.h>


Partie initPartie(int nbJ, int nbT, int scrMax, int capital, int nbCartes, int nbPoints){
    Partie rep;
    Joueur lst[nbJ];

    rep.nbJoueur = nbJ;
    rep.nbTour = nbT;
    rep.scoreMax = scrMax;
}