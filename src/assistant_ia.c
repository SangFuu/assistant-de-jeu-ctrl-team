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


static void lireNom(char *nom, int taille) {
    if (fgets(nom, taille, stdin) == NULL) { nom[0] = '\0'; return; }
    nom[strcspn(nom, "\n")] = '\0';
}

void afficherClassement(const Partie *p) {
    int ordre[MAX_JOUEURS], rangs[MAX_JOUEURS];
    classer(p, ordre, rangs);
    printf("\nClassement :\n");
    for (int i = 0; i < p->nb_joueurs; i++) {
        const Joueur *j = &p->joueurs[ordre[i]];
        printf("%d. %-30s %6d%s\n", rangs[i], j->nom, j->score,
               j->elimine ? "  (éliminé)" : "");
    }
}
