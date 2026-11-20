#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include <partie.h>
#include <regle.h>

bool creerPartie(Partie *p, const Regle *r){
    if(regleValide){
        p->regle = r;
        return true;
    }else{
        return false;
    }
}

bool ajouterJoueur(Partie *p, const char *nom){
    Joueur newJoueur;
    for(int i = 0; i < p->nb_joueurs; i++){
        if(p->joueurs[i] == null){
            p->joueurs[i] = initialiserJoueur(newJoueur, nom, p->regle.score_depart);
            return true;
        }
    }
    return false; //Le cas ou tous les joueurs ont deja été créé
}