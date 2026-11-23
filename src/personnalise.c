#include <stdbool.h>
#include <stdio.h>
#include <regle.h>
#include <saisie.h>
#include <personnalise.h>

bool questionnairePersonnalise(Regle *r)
{
    *r = (Regle){0};   // on part d'une regle vide, sans aucune borne

    r->score_depart = lireEntier("Score de depart : ");

    int choix = lireChoix("Qui gagne ? 1 = le plus haut score, 2 = le plus bas : ", 1, 2);
    r->plus_haut_gagne = (choix == 1);

    r->nb_categories = lireChoix("Nombre de categories de points (1 = score simple) : ", 1, 20);

    int sens = lireChoix("Le score : 1 = monte, 2 = descend : ", 1, 2);
    bool descend = (sens == 2);
    bool monte = (sens == 1);

    if (lireOuiNon("Y a-t-il une limite ? (o/n) : "))
    {
        int limite = lireEntier("Valeur de la limite : ");

        if (descend && limite >= r->score_depart)
        {
            printf("La limite doit etre sous le score de depart.\n");
            return false;
        }

        if (monte && limite <= r->score_depart)
        {
            printf("La limite doit etre au dessus du score de depart.\n");
            return false;
        }

        // que se passe-t-il quand un joueur atteint la limite ?
        bool unEffet = false;

        if (lireOuiNon("La partie se termine quand un joueur l'atteint ? (o/n) : "))
        {
            r->cible = (Borne){true, limite};
            unEffet = true;
        }

        // l'elimination n'a de sens que si le score descend
        if (descend && lireOuiNon("Le joueur qui l'atteint est elimine ? (o/n) : "))
        {
            r->seuil_elimination = (Borne){true, limite};
            unEffet = true;
        }

        if (lireOuiNon("On ne peut pas depasser la limite ? (o/n) : "))
        {
            if (descend)
            {
                r->score_min = (Borne){true, limite};
            }
            else
            {
                r->score_max = (Borne){true, limite};
            }
            r->si_depasse = DEPASSEMENT_REFUSE;
            unEffet = true;
        }

        if (!unEffet)
        {
            printf("La limite doit avoir au moins un effet.\n");
            return false;
        }
    }

    int manches = lireChoix("Nombre de manches (0 = pas de manches) : ", 0, 100);
    if (manches > 0)
    {
        r->nb_manches = (Borne){true, manches};
    }

    return regleValide(r);
}
