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

static Etat etatEnJeu(Partie *p, int *manche) {
    printf("\n--- Manche %d ---\n", *manche);
    jouerTour(p);

    // Fin de partie vérifiée APRÈS le tour complet
    (*manche)++;
    if (partieTerminee(p) ||
        (p->regle.nb_manches.active && *manche > p->regle.nb_manches.valeur))
        return ETAT_FIN_PARTIE;

    while (1) {
        printf("\n1. Manche suivante\n2. Annuler la dernière saisie\n");
        printf("3. Sauvegarder\n4. Classement\n5. Sauvegarder et revenir au menu\n");
        switch (lireChoix("Votre choix : ", 1, 5)) {
            case 1: return ETAT_EN_JEU;
            case 2: menuAnnuler(p); break;
            case 3: menuSauvegarder(p); break;
            case 4: afficherClassement(p); break;
            case 5: menuSauvegarder(p); return ETAT_MENU;
        }
    }
}


static Etat etatFinPartie(const Partie *p) {
    printf("\n=== Fin de la partie ===\n");
    afficherClassement(p);
    return ETAT_MENU;
}

void lancerAssistant(void) {
    printf("Je me présente, je suis votre assistant de jeu\n");
    printf("Je vais tenir les scores de votre partie.\n");

    Etat etat  = ETAT_MENU;
    Partie p ;
    int manche = 1;
    while (etat != ETAT_QUITTER) {
        switch (etat) {
            case ETAT_MENU:          etat = etatMenu(&partie, &manche); break;
            case ETAT_CHOIX_REGLE:   etat = etatChoixRegle(&partie); break;
            case ETAT_AJOUT_JOUEURS: manche = 1;
                                     etat = etatAjoutJoueurs(&partie); break;
            case ETAT_EN_JEU:        etat = etatEnJeu(&partie, &manche); break;
            case ETAT_FIN_PARTIE:    etat = etatFinPartie(&partie); break;
            default:                 etat = ETAT_QUITTER; break;
        }
    }
    printf("A tres vite, pour une nouvelle partie !\n");
}
