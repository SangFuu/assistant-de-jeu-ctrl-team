#ifndef PARTIE_H
#define PARTIE_H

#include <stdbool.h>
#include <regle.h>
#include <joueur.h>
#include <historique.h>

#define MAX_JOUEURS 16

typedef struct {
    Regle regle;
    int         nb_joueurs;
    Historique  *historique;
    Joueur      joueurs[MAX_JOUEURS];
} Partie;

bool creerPartie(Partie *p, const Regle *r);
bool ajouterJoueur(Partie *p, const char *nom);
bool saisirPoints(Partie *p, int indice_joueur, int valeur);
bool annulerDerniereSaisie(Partie *p);
bool partieTerminee(const Partie *p);
int indiceGagnant(const Partie *p);

#endif