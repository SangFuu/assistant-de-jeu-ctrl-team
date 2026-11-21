#include <stdbool.h>
#include <stdlib.h>
#include <saisie.h>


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