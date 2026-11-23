#ifndef ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H
#define ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H

#include <stdbool.h>
#include <regle.h>
#include <partie.h>

void lancerAssistant(void);
void afficherClassement(const Partie *p);

bool questionnairePersonnalise(Regle *r);   // Adnane
void jouerTour(Partie *p);                  // Samuel
bool menuReprendre(Partie *p);              // Khaled
void menuAnnuler(Partie *p);                // Khaled
void menuSauvegarder(Partie *p);            // Khaled
#endif //ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H
