typedef struct{
    int nbJoueur;
    int nbTour;
    int scoreMax;
    Joueur lstJoueur[]; //a toujours initialiser avec le nombre de joueur
}Partie;

typedef struct{
    int nbPoints; //egal à -1 si pas nécessaire dans la regle
    int capital; //egal à -1 si pas de capital dans la regle
    int nbCartes; //egal à -1 si pas nécessaire dans la regle
}Joueur;