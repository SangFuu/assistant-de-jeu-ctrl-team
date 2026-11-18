#ifndef ASSISTANT_JEU_CTRL_TEAM_REGLE_H
#define ASSISTANT_JEU_CTRL_TEAM_REGLE_H
#include <stdbool.h>

// une borne optionnelle : si active vaut false, il n'y a pas de borne
// (0 reste une vraie valeur, on ne l'utilise plus pour dire "pas de limite")
typedef struct {
    bool active;
    int  valeur;
} Borne;

// ce qui se passe quand le score sort de ses bornes (plancher / plafond)
typedef enum {
    DEPASSEMENT_REFUSE,    // la saisie est refusee, le score ne change pas
    DEPASSEMENT_PLAFONNE,  // le score est ramene a la borne
    DEPASSEMENT_ACCEPTE    // le score depasse la borne sans probleme
} Depassement;

// une seule regle de comptage : tout est un parametre
typedef struct {
    int         score_depart;      // score de chaque joueur au debut
    Borne       saisie_min;        // plus petite valeur acceptee pour une saisie
    Borne       saisie_max;        // plus grande valeur acceptee pour une saisie
    Borne       score_min;         // plancher du score
    Borne       score_max;         // plafond du score
    Depassement si_depasse;        // que faire si le score sort de [score_min, score_max]
    Borne       cible;             // la partie se termine quand un joueur l'atteint
    Borne       seuil_elimination; // un joueur est elimine quand son score <= cette valeur
    Borne       nb_manches;        // nombre de manches de la partie
    bool        plus_haut_gagne;   // true : le plus haut score gagne, false : le plus bas
    int         nb_categories;     // nombre de categories de points (1 = score simple)
} Regle;

// ajoute valeur au score en respectant la regle ; false si la saisie est refusee
bool appliquerSaisie(const Regle *r, int score_actuel, int valeur, int *nouveau_score);

// vrai si le score est sous le seuil d'elimination de la regle
bool estElimine(const Regle *r, int score);

// vrai si la cible est atteinte (vers le haut ou vers le bas selon le score de depart)
bool cibleAtteinte(const Regle *r, int score);

// vrai si les reglages ont un sens (utile pour le mode Personnalise)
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
