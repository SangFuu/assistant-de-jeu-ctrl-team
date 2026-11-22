#ifndef PERSONNALISE_H
#define PERSONNALISE_H

#include <stdbool.h>
#include <regle.h>

// pose des questions simples a l'utilisateur et remplit la regle avec ses reponses
// renvoie true si la regle obtenue est valide
bool questionnairePersonnalise(Regle *r);

#endif
