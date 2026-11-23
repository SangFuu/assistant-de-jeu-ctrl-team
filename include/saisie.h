#ifndef SAISIE_H
#define SAISIE_H
#include <stdbool.h>



bool convertirEntier(const char *texte, int *resultat);
int  lireEntier(const char *question);
bool lireOuiNon(const char *question);
int  lireChoix(const char *question, int min, int max);



#endif