#include "stdlib.h"
#include "stdio.h"
#include "stdbool.h"
#include "stdint.h"
#include "regle.h"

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
    //pour savoir le capital de jetons d'un joueur il faut son capital actuel sous forme de pointeur
    //car on veut pouvoir le modifie en fonction de la variation donc le deuxieme parametre var
    *capital = *capital + var;
    //on modifie alors le capital actuel en fonction de si la variation est positive ou negative
    if (*capital <= 0) {
        //enfin on verifie si le capital est egale ou inferieur a 0 car un joueur avec un tel capital est eliminé
        //on gerera ça dans le fichier assistant_ia.c
        return *capital;
        //on retourne son nv capital
    }
    else {
        //meme cas si le capital est superieur car positif
        return *capital;
    }
}

int carteDetenues() {

}

int scoreCategories(int *categorie, int nb_categories) {
    //en parametre on va prendre un tableau avec les categories definies
    //avec nb_categories choisis par l'utilisateurs qui ne pourra pas depasser 4 car definit
    //dans le regle.h
    int score = 0;
    //on definit une variable score qui va donner le score final par categories
    if  (1 <= nb_categories && nb_categories <= MAX_CATEGORIES) {
        //on parcours le tableau de categorie
        for (int i = 0; i < nb_categories; i++) {
            //on additionne toutes les valeurs du tableau ensemble
            score = score + categorie[i];
        }
    }
    else{
            printf("le nombre de categories ne peut pas etre egale a 0 ou negative !\n");
        }
    //on renvoie le score totale de toutes les categories
    return score;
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