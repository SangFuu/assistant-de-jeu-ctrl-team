#ifndef ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H
#define ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H

#include <stdbool.h>
#include <partie.h>

void menuAnnuler(Partie *p);
void menuSauvegarder(const Partie *p);
bool menuReprendre(Partie *p);
void jouerTour(Partie *p);


#endif //ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H
