#include <stdbool.h>
#include <stdlib.h>
#include <saisie.h>
#include <stdio.h>


bool convertirEntier(const char *texte, int *resultat)
{
    char *fin;
    long nombre = strtol(texte, &fin, 10);

    if(fin != texte   &&    (*fin  == '\0' || *fin == '\n'))
    {
        *resultat = (int)nombre;
        return true;
    }
    return false;

}

int lireEntier(const char *question)
{
    char ligne[64];
    int n;

    while (1)
    {
        printf("%s", question);

        if (fgets(ligne, sizeof ligne, stdin) == NULL)
        {
            return 0;
        }

        else if((convertirEntier(ligne, &n)) == true)
        {
            return n;
        }

        else
        {
            printf("Ce n'est pas un nombre.\n");
        }
    }
}


bool lireOuiNon(const char *question)
{
    char ligne[64];
    while(1)
    {
        printf("%s", question);

        if (fgets(ligne, sizeof ligne, stdin) == NULL)
        {
            return false;
        }

        else if(ligne[0] == 'o' ||  ligne[0] == 'O')
        {
            return true;
        }

        else if(ligne[0] == 'n'  ||  ligne[0] == 'N')
        {
            return false;
        }

        else    
        {
            printf("Reponds par o ou n.\n");
        }
    }
}





int lireChoix(const char *question, int min, int max)
{
    while(1)
    {
        int n = lireEntier(question);

        if(n >= min && n <= max)
        {
            return n;
        }

        else    
        {
            printf("Choisis un nombre entre %d et %d.\n", min, max);        
        }
    }
}