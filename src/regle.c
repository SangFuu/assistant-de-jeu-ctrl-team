#include "stdlib.h"
#include "stdio.h"
#include "stdbool.h"
#include "stdint.h"

int cumulPoints(int *score_now, int points_win) {
    //pointeur sur score_now pour modifier directement la valeur actuelle
    //pas besoins de cree une variable new_score
    *score_now = *score_now + points_win;
    //on modifie ensuite le score actuel
    //puis on retourne sa nouvelle valeur
    return *score_now;
}

bool cibleExact(int *score_now, int points_win, const int cible) {
    // ici pointeur sur score_now car on va modifie le score et on fait une verification
    if (*score_now +points_win > cible) {
        //si le score est superieur a la cible visé ça retourne false
        //et on reste au score actuel
        return false;
    }
    else{
        //sinon on retourne true et on modifie le score
        *score_now += points_win;
        return true;
    }
}

int capitalJetons(int *capital, int var) {
        *capital = *capital + var;
        if (*capital <= 0) {
            return *capital;
        }
        else {
            return *capital;
        }
}

int carteDetenues() {

}

int scoreCategories() {

}

int mancheGagnees(int manche_win, bool manche_gagnees) {
    //on prends en parametre le nombre de manche gagnees enfin on verifie si la manche jouee
    //actuellement  est gagnee
    if (manche_gagnees == true) {
        //ensuite on verifie donc si la manche est gagné
        //si c'est le cas on ajoute + 1 au nombre de manche gagnée
        return manche_win++;
    }
    else {
        //sinon on renvoie seulement le nombre de manche gagne initialement
        return manche_win;
    }
}