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
}

int capitalJetons() {

}

int carteDetenues() {

}

int scoreCategories() {

}

int mancheGagnees() {

}