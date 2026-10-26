#ifndef ASSISTANT_JEU_CTRL_TEAM_REGLE_H
#define ASSISTANT_JEU_CTRL_TEAM_REGLE_H
#define MAX_CATEGORIES 4
#include <stdbool.h>

typedef enum {
    CUMUL_POINTS,
    CIBLE_EXACTE,
    CAPITAL_JETONS,
    CARTES_DETENUES,
    CATEGORIES,
    MANCHES_GAGNEES
} TypeComptage;

int cumulPoints(int *score_now, int points_win);

bool cibleExact(int *score_now, int points_win, const int cible);

int capitalJetons(int *capital, int var);

//int carteDetenues();

int scoreCategories(int *categorie, int nb_categories);

int mancheGagnees(int manche_win, bool manche_gagnees);


#endif