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

bool annulerDerniereSaisie(Partie *p){
    Saisie derniere:

    if (p == null){
        return false;
    }

    if(!derniereSaisie(&p->historique, &derniere)){
        return false;
    }

    if(derniere.indice_joueur < 0 || derniere.indice_joueur >= p->nb_joueurs){
        return false;
    }

    p->joueurs[derniere.indice_joueur].score = s.ancien_score;
    p->joueurs[derniere.indice_joueur].elimine = derniere.ancien_elimine;

    return retirerDerniereSaisie(&p->historique);
}