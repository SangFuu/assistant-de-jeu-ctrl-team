#ifndef ASSISTANT_JEU_CTRL_TEAM_REGLE_H
#define ASSISTANT_JEU_CTRL_TEAM_REGLE_H
#define MAX_CATEGORIES 4
#include <stdbool.h>

typedef enum { VICTOIRE_MAX, VICTOIRE_MIN } SensVictoire;

typedef struct {
    int  cible;              // score à atteindre, 0 = pas de cible
    bool cible_exacte;       // true = interdit de dépasser la cible
    SensVictoire sens;       // le plus haut ou le plus bas gagne
    int  nb_manches;         // 0 = pas de limite
    int  score_depart;       // ex. capital de jetons au début
    bool elimination_a_zero; // joueur éliminé s'il tombe à 0
    int  nb_categories;      // 1 = score simple
} Regle;

int cumulPoints(int *score_now, int points_win);

bool cibleExact(int *score_now, int points_win, const int cible);

int capitalJetons(int *capital, int var);

//int carteDetenues();

int scoreCategories(int *categorie, int nb_categories);

int mancheGagnees(int manche_win, bool manche_gagnees);


#endif