#include "stdlib.h"
#include "stdio.h"
#include "stdbool.h"
#include "regle.h"




void lancerAssistant() {

}

void initialiserPartie() {

}

TypeComptage choisirRegle() {
    int choix;

    printf("1. Cumul Points\n");
    printf("2. Cible Exacte\n");
    printf("3. Capital de Jetons\n");
    printf("4. Cartes Detenues\n");
    printf("5. Score Categories\n");
    printf("6. Manches Gagnées\n");

    printf("Choisissez votre regle ?\n");
    scanf("%d",&choix);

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
            printf("Regle non valide !\n");
            return CUMUL_POINTS;
    }
}

void saisirPoints() {

}

void appliquerRegle() {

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