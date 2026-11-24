#ifndef ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H
#define ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H

#include <stdbool.h>
#include <regle.h>
#include <partie.h>

<<<<<<< HEAD
void lancerAssistant(void);
void afficherClassement(const Partie *p);
=======
void menuAnnuler(Partie *p);
void menuSauvegarder(const Partie *p);
bool menuReprendre(Partie *p);
void jouerTour(Partie *p);
>>>>>>> origin/dev

void jouerTour(Partie *p);                  // Samuel
bool menuReprendre(Partie *p);              // Khaled
void menuAnnuler(Partie *p);                // Khaled
void menuSauvegarder(const Partie *p);      // Khaled

#endif //ASSISTANT_JEU_CTRL_TEAM_ASSISTANT_IA_H