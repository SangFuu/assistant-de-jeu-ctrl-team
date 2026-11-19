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


static Etat etatMenu(Partie *p, int *manche) {
    printf("\n=== Assistant de jeu ===\n");
    printf("1. Nouvelle partie\n2. Reprendre une partie\n3. Quitter\n");
    switch (lireChoix("Votre choix : ", 1, 3)) {
        case 1:
            return ETAT_CHOIX_REGLE;
        case 2:
            if (menuReprendre(p)) {
                *manche = 1;   // a voir avec khaled
                return ETAT_EN_JEU;
            }
            return ETAT_MENU;
        default:
            return ETAT_QUITTER;
    }
}


static Etat etatChoixRegle(Partie *p) {
    const char *noms[] = {"Blackjack", "Bataille", "Uno", "1000 bornes",
                          "Domino", "7 Wonders", "Dobble"};
    const Regle *regles[] = {&REGLE_BLACKJACK, &REGLE_BATAILLE, &REGLE_UNO,
                             &REGLE_MILLE_BORNES, &REGLE_DOMINO,
                             &REGLE_SEVEN_WONDERS, &REGLE_DOBBLE};

    printf("\nChoix du jeu :\n");
    for (int i = 0; i < 7; i++)
        printf("%d. %s\n", i + 1, noms[i]);
    printf("8. Personnalisé\n9. Retour au menu\n");

    int choix = lireChoix("Votre jeu : ", 1, 9);
    if (choix == 9)
        return ETAT_MENU;

    Regle r;
    if (choix == 8) {
        if (!questionnairePersonnalise(&r)) {
            printf("Réglages invalides, aucune partie créée.\n");
            return ETAT_CHOIX_REGLE;
        }
    } else {
        r = *regles[choix - 1];
        if (lireOuiNon("Modifier les réglages de ce jeu ?")) {
            if (!questionnairePersonnalise(&r)) {
                printf("Réglages invalides, aucune partie créée.\n");
                return ETAT_CHOIX_REGLE;
            }
        }
    }

    if (!creerPartie(p, &r)) {
        printf("Impossible de créer la partie.\n");
        return ETAT_MENU;
    }
    return ETAT_AJOUT_JOUEURS;
}

static Etat etatAjoutJoueurs(Partie *p) {
    int n = lireChoix("Nombre de joueurs : ", 2, MAX_JOUEURS);
    char nom[TAILLE_NOM];
    int i = 0;
    while (i < n) {
        printf("Nom du joueur %d : ", i + 1);
        lireNom(nom, TAILLE_NOM);
        if (nom[0] == '\0' || !ajouterJoueur(p, nom))
            printf("Nom vide ou déjà pris, recommencez.\n");
        else
            i++;
    }
    return ETAT_EN_JEU;
}

