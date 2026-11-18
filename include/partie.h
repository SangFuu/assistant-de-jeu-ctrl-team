#include <regle.h>
#include <joueur.h>


typedef struct {
    Regle      regle;
    int        nb_joueurs;
    Historique historique;
    Joueur     joueurs[];
} Partie;

bool creerPartie(Partie *p, const Regle *r);

bool ajouterJoueur(Partie *p, const char *nom);

bool partieTerminee(const Partie *p);