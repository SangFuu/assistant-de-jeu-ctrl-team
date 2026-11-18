#include <string.h>
#include <stdio.h>

#include <partie.h>
#include <classement.h>
#include <regle.h>
#include <saisie.h>
#include <assistant_ia.h>


typedef enum {
    ETAT_MENU,
    ETAT_CHOIX_REGLE,
    ETAT_AJOUT_JOUEURS,
    ETAT_EN_JEU,
    ETAT_FIN_PARTIE,
    ETAT_QUITTER
} Etat;

