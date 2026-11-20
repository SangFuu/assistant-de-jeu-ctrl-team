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
    
}