#ifndef ASSISTANT_JEU_CTRL_TEAM_REGLE_H
#define ASSISTANT_JEU_CTRL_TEAM_REGLE_H
#define MAX_CATEGORIES 7
#include <stdbool.h>

typedef enum { VICTOIRE_MAX, VICTOIRE_MIN } SensVictoire;

typedef struct {
    int  cible;              // score à atteindre, 0 = pas de cible
    bool cible_exacte;       // true = interdit de depasser la cible
    SensVictoire sens;       // le plus haut ou le plus bas gagne
    int  nb_manches;         // 0 = pas de limite
    int  score_depart;       // ex. capital de jetons au début
    bool elimination_a_zero; // joueur éliminé s'il tombe à 0
    int  nb_categories;      // 1 = score simple
} Regle;


bool appliquerSaisie(const Regle *r, int score_actuel, int valeur, int *nouveau_score);

bool estElimine(const Regle *r, int score);

// renvoie true si les reglages ont un sens (utile pour le mode Personnalise)
bool regleValide(const Regle *r);

// reglages d'exemple : ce sont juste des parametres par defaut
extern const Regle REGLE_BLACKJACK;
extern const Regle REGLE_BATAILLE;
extern const Regle REGLE_UNO;
extern const Regle REGLE_MILLE_BORNES;
extern const Regle REGLE_DOMINO;
extern const Regle REGLE_SEVEN_WONDERS;
extern const Regle REGLE_DOBBLE;


#endif
