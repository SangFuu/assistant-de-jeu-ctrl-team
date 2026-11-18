#include <gtest/gtest.h>
extern "C" {
#include <classement.h>
}

static void remplir(Partie *p, const int scores[], int nbr_jrs, bool plus_haut) {
    *p = Partie{};                      // tout à zéro
    p->regle.plus_haut_gagne = plus_haut;
    p->nb_joueurs = nbr_jrs;
    for (int i = 0; i < nbr_jrs; i++)
        p->joueurs[i].score = scores[i];
}


TEST(Classement, PlusHautGagne) {
    Partie p; int s[] = {10, 30, 20};
    remplir(&p, s, 3, true);
    int ordre[MAX_JOUEURS], rangs[MAX_JOUEURS];
    classer(&p, ordre, rangs);
    EXPECT_EQ(ordre[0], 1); EXPECT_EQ(ordre[1], 2); EXPECT_EQ(ordre[2], 0);
    EXPECT_EQ(rangs[0], 1); EXPECT_EQ(rangs[1], 2); EXPECT_EQ(rangs[2], 3);
}

TEST(Classement, PlusBasGagne) {
    Partie p; int s[] = {10, 30, 20};
    remplir(&p, s, 3, false);
    int ordre[MAX_JOUEURS], rangs[MAX_JOUEURS];
    classer(&p, ordre, rangs);
    EXPECT_EQ(ordre[0], 0); EXPECT_EQ(ordre[1], 2); EXPECT_EQ(ordre[2], 1);
}

