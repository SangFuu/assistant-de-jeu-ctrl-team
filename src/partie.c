#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>

#include <partie.h>
#include <regle.h>

bool creerPartie(Partie *p, const Regle *r) {
    if (!regleValide(r)) {
        return false;
    }
    p->regle = *r;
    p->nb_joueurs = 0;
    return true;
}

bool ajouterJoueur(Partie *p, const char *nom) {
    for (int i = 0; i < p->nb_joueurs; i++) {
        if (p->joueurs[i].nom == NULL) {
            p->joueurs[i] = initialiserJoueur(&p->joueurs[i], nom, p->regle.score_depart);
            return true;
        }
    }
    return false; // Le cas ou tous les joueurs ont deja été créé
}

bool saisirPoints(Partie *p, int indice_joueur, int valeur) {
    if (indice_joueur < 0 || indice_joueur >= p->nb_joueurs) {
        return false;
    }

    Joueur *j = &p->joueurs[indice_joueur];
    if (j->elimine) {
        return false;
    }

    int nouveau;
    if (!appliquerSaisie(&p->regle, j->score, valeur, &nouveau)) {
        return false;
    }

    j->score = nouveau;
    if (estElimine(&p->regle, j->score)) {
        j->elimine = true;
    }
    return true;
}

bool partieTerminee(const Partie *p) {
    int actifs = 0;

    for (int i = 0; i < p->nb_joueurs; i++) {
        const Joueur *j = &p->joueurs[i];
        if (j->elimine) {
            continue;
        }
        actifs++;

        if (p->regle.cible > 0 && j->score >= p->regle.cible) {
            return true;
        }
    }

    if (p->regle.elimination_a_zero && actifs <= 1) {
        return true;
    }

    return false;
}

int indiceGagnant(const Partie *p) {
    int meilleur = -1;

    for (int i = 0; i < p->nb_joueurs; i++) {
        if (p->joueurs[i].elimine) {
            continue;
        }
        if (meilleur == -1) {
            meilleur = i;
        } else if (p->regle.sens == VICTOIRE_MAX
                   && p->joueurs[i].score > p->joueurs[meilleur].score) {
            meilleur = i;
        } else if (p->regle.sens == VICTOIRE_MIN
                   && p->joueurs[i].score < p->joueurs[meilleur].score) {
            meilleur = i;
        }
    }
    return meilleur;
}

bool annulerDerniereSaisie(Partie *p) {
    Saisie derniere;

    if (p == NULL) {
        return false;
    }

    if (!derniereSaisie(&p->historique, &derniere)) {
        return false;
    }

    if (derniere.indice_joueur < 0 || derniere.indice_joueur >= p->nb_joueurs) {
        return false;
    }

    p->joueurs[derniere.indice_joueur].score = derniere.ancien_score;
    p->joueurs[derniere.indice_joueur].elimine = derniere.ancien_elimine;

    return retirerDerniereSaisie(&p->historique);
}