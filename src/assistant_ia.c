#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <regle.h>

#include <assistant_ia.h>
#include <historique.h>
#include <stockage.h>

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define FICHIER_BD_DEFAUT "assistant_jeu.db"
#define MAX_PARTIES_LISTE 50

static bool lireEntierLocal(int *resultat) {
    char tampon[64];
    if (fgets(tampon, sizeof(tampon), stdin) == NULL) {
        return false;
    }

    char *fin = NULL;
    errno = 0;
    long val = strtol(tampon, &fin, 10);
    if (fin == tampon || errno == ERANGE || val < INT_MIN || val > INT_MAX) {
        return false;
    }
    while (*fin == ' ' || *fin == '\t' || *fin == '\r' || *fin == '\n') {
        fin++;
    }
    if (*fin != '\0') {
        return false;
    }

    *resultat = (int)val;
    return true;
}

void menuAnnuler(Partie *p) {
    if (p == NULL) {
        return;
    }

    Saisie derniere;
    if (!derniereSaisie(&p->historique, &derniere)) {
        printf("Rien a annuler.\n");
        return;
    }

    const char *nom = "joueur inconnu";
    if (derniere.indice_joueur >= 0 && derniere.indice_joueur < p->nb_joueurs) {
        nom = p->joueurs[derniere.indice_joueur].nom;
    }

    /* A decommenter quand Samuel aura ajoute src/partie.c dans CMakeLists.txt :
    if (annulerDerniereSaisie(p)) {
        printf("Saisie annulee pour %s (%+d pts -> score restaure a %d).\n",
            nom, derniere.valeur, derniere.ancien_score);
    } else {
        printf("Impossible d'annuler la derniere saisie.\n");
    }
    */
    (void)nom;
}

void menuSauvegarder(const Partie *p) {
    if (p == NULL) {
        return;
    }

    if (sauvegarderPartie(FICHIER_BD_DEFAUT, p)) {
        printf("Partie sauvegardee avec succes dans '%s'.\n", FICHIER_BD_DEFAUT);
    } else {
        printf("Erreur lors de la sauvegarde de la partie.\n");
    }
}

bool menuReprendre(Partie *p) {
    if (p == NULL) {
        return false;
    }

    ResumePartie resumes[MAX_PARTIES_LISTE];
    int nb = listerParties(FICHIER_BD_DEFAUT, resumes, MAX_PARTIES_LISTE);
    if (nb <= 0) {
        printf("Aucune partie sauvegardee disponible.\n");
        return false;
    }

    printf("\n--- Parties sauvegardees ---\n");
    for (int i = 0; i < nb; i++) {
        printf("  [%d] %s (%d joueur%s)\n",
            resumes[i].id,
            resumes[i].date,
            resumes[i].nb_joueurs,
            resumes[i].nb_joueurs > 1 ? "s" : "");
    }
    printf("Entrez l'ID de la partie a reprendre (0 pour annuler) : ");

    int id_choisi = 0;
    if (!lireEntierLocal(&id_choisi) || id_choisi <= 0) {
        printf("Reprise annulee.\n");
        return false;
    }

    if (chargerPartie(FICHIER_BD_DEFAUT, id_choisi, p)) {
        printf("Partie #%d chargee (%d joueur%s).\n", id_choisi, p->nb_joueurs, p->nb_joueurs > 1 ? "s" : "");
        return true;
    }

    printf("Impossible de charger la partie #%d.\n", id_choisi);
    return false;
}

void jouerTour (Partie *p){
    int taille = p->nb_joueurs;
    int rep;

    for (int i = 0; i < taille; i++){
        if(p->joueurs[i].elimine){
            continue;
        }
        printf("C'est à %s d'entrer son score:\n", p->joueurs[i].nom);
        scanf("%d", &rep);
        if(saisirPoints(p, &p->joueurs[i].score, rep)){
            printf("au suivant !\n");
        }else{
            printf("La saisie est incorrecte.\n");
            i--;
        }
    }
}

