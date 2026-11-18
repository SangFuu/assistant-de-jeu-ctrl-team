#include <stdbool.h>

#define TAILLE_NOM 30

typedef struct { char nom[TAILLE_NOM]; int score; bool elimine; } Joueur;

void initialiserJoueur(Joueur *j, const char *nom, int score_depart);
