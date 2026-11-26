#ifndef STOCKAGE_H
#define STOCKAGE_H

#include <stdbool.h>
#include <partie.h>

typedef struct{
    int id;
    char date[20];
    int nb_joueurs;
} ResumePartie;

bool sauvegarderPartie(const char *fichier_bd, const Partie *p);
bool chargerPartie(const char *fichier_bd, int id_partie, Partie *p);
int listerParties(const char *fichier_bd, ResumePartie parties[], int max);

#endif