#include "stdlib.h"
#include "stdio.h"
#include "stdbool.h"
#include "regle.h"

#include "assistant_ia.h"




void lancerAssistant() {
    printf("Bienvenue !\n");
    printf("L'assistant ia vient de se lancer !\n");
    printf("Afin de pouvoir jouer nous vous demanderont de choisir une regle .\n");
    //lancement de l'assistant IA

    TypeComptage choix = choisirRegle();
    //appel de la fonction choisirRegle pour connaitre la regle choisit de l'utilisateur
    initialiserPartie();

    printf("Regle choisi : %d\n",choix);
    //affichage de la regle choisit a l'ecran
}


void initialiserPartie() {
    //nombres de joueurs
    int nbr_j;

    printf("Initialisation d'une partie !\n");
    printf("Combien de joueurs vont joués ?\n");
    scanf("%d",&nbr_j);

    if (nbr_j <= 0) {
        //on verifie que le nombre de joueurs est bien égal a au moins 1
        printf("Il faut au minimum un joueurs\n");
    }
    else {
        //on affiche le nombre de joueurs initialisés
        printf("Il y a donc %d nombres de joueurs\n", nbr_j);
    }
}

TypeComptage choisirRegle() {
    //on cree une variable choix qui va prendre le choix de l'utilisateur
    int choix;

    //on lui affiche les choix possible
    printf("1. Cumul Points\n");
    printf("2. Cible Exacte\n");
    printf("3. Capital de Jetons\n");
    printf("4. Cartes Detenues\n");
    printf("5. Score Categories\n");
    printf("6. Manches Gagnées\n");

    //ensuite on lui demande de faire son choix et de mettre le choix de l'utilisateur
    //a l'adresse de la case memoire de choix afin que choix prenne cette valeur
    printf("Choisissez votre regle ?\n");
    scanf("%d",&choix);

    //enfin a l'aide d'un switch on va determiner quelle regle de comptage est choisi
    //en fonction de notre type enumere placer dans regle.h
    switch (choix) {
        case 1:
            return CUMUL_POINTS;
        case 2:
            return CIBLE_EXACTE;
        case 3:
            return CAPITAL_JETONS;
        case 4:
            return CARTES_DETENUES;
        case 5:
            return CATEGORIES;
        case 6:
            return MANCHES_GAGNEES;
        default:
            //on est partis sur le principe que par defaut un utilisateur entrant
            //un nombre hors du cadre des regles se verra jouer avec CUMUL_POINTS
            printf("Regle non valide !\n");
            return CUMUL_POINTS;
    }
}

void saisirPoints() {

}

void appliquerRegle(TypeComptage regle) {
}

bool verifierFinPartie() {

}

void afficherClassement() {

}

void annulerDerniereSaisie() {

}

void reprendrePartie() {

}

void consulterHistorique() {

}