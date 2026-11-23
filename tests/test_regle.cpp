#include <gtest/gtest.h>

extern "C" 
{
#include <regle.h>
}

// premiers tests pour verifier que la chaine CMake + GoogleTest marche
// (les autres tests de regle.c viennent ensuite)

TEST(AppliquerSaisie, CumulSimple) 
{
    Regle r = {};
    int nouveau = 0;
    EXPECT_TRUE(appliquerSaisie(&r, 10, 5, &nouveau));
    EXPECT_EQ(nouveau, 15);
}

TEST(AppliquerSaisie, PlafondDepasseRefuse) 
{
    Regle r = {};
    r.score_max = Borne{true, 21};
    r.si_depasse = DEPASSEMENT_REFUSE;
    int nouveau = 999;
    EXPECT_FALSE(appliquerSaisie(&r, 18, 5, &nouveau));
    EXPECT_EQ(nouveau, 999);
}

TEST(AppliquerSaisie, ValeurNegative) 
{
    Regle r = {}; 
    int nouveau = 0;
    EXPECT_TRUE(appliquerSaisie(&r, 100, -30, &nouveau)); 
    EXPECT_EQ(nouveau, 70);                             
}


TEST(AppliquerSaisie, PlafondAtteint)
{
    Regle r = {};
    r.score_max = Borne{true, 21};
    int nouveau = 0;
    EXPECT_TRUE(appliquerSaisie(&r, 18, 3, &nouveau));
    EXPECT_EQ(nouveau, 21);
}


TEST(AppliquerSaisie, PlafondRamene)
{
    Regle r = {};
    r.score_max = Borne{true, 21};
    r.si_depasse = DEPASSEMENT_PLAFONNE;
    int nouveau = 0;
    EXPECT_TRUE(appliquerSaisie(&r, 18, 5, &nouveau));
    EXPECT_EQ(nouveau, 21);
}

TEST(AppliquerSaisie, DepassementAccepte)
{
    Regle r = {};
    r.score_max = Borne{true, 100};
    r.si_depasse = DEPASSEMENT_ACCEPTE;
    int nouveau = 0;
    EXPECT_TRUE(appliquerSaisie(&r, 95, 10, &nouveau));
    EXPECT_EQ(nouveau, 105);
}

TEST(AppliquerSaisie, PlancheRefuse)
{
    Regle r = {};
    r.score_min = Borne{true, 0};
    int nouveau = 999;
    EXPECT_FALSE(appliquerSaisie(&r, 5, -10, &nouveau));
    EXPECT_EQ(nouveau, 999);
}

TEST(AppliquerSaisie, BornesDeSaisie)
{
    Regle r = {};
    r.saisie_min = Borne{true, 0};
    r.saisie_max = Borne{true, 10};
    int nouveau = 0;
    EXPECT_TRUE(appliquerSaisie(&r, 0, 10, &nouveau));    // 10 est dans [0, 10] : accepté
    EXPECT_FALSE(appliquerSaisie(&r, 0, 11, &nouveau));   // 11 dépasse le maximum : refusé
    EXPECT_FALSE(appliquerSaisie(&r, 0, -1, &nouveau));   // -1 est sous le minimum : refusé
}

TEST(EstElimine, AuSeuil)
{
    Regle r = {};
    r.seuil_elimination = Borne{true, 0};
    EXPECT_TRUE(estElimine(&r, 0));
    EXPECT_TRUE(estElimine(&r, -5));
    EXPECT_FALSE(estElimine(&r, 1));
}

TEST(CibleAtteinte, VersLeHaut)
{
    Regle r = {};
    r.cible = Borne{true, 500};
    EXPECT_FALSE(cibleAtteinte(&r, 499));
    EXPECT_TRUE(cibleAtteinte(&r, 500));
}

TEST(CibleAtteinte, VersLeBas)
{
    Regle r = {};
    r.score_depart = 100;
    r.cible = Borne{true, 0};
    EXPECT_FALSE(cibleAtteinte(&r, 1));
    EXPECT_TRUE(cibleAtteinte(&r, 0));
}

TEST(CibleAtteinte, SansCible)
{
    Regle r = {};
    EXPECT_FALSE(cibleAtteinte(&r, 1000));
}

TEST(RegleValide, RegleVideInvalide)
{
    Regle r = {};                  // nb_categories vaut 0
    EXPECT_FALSE(regleValide(&r));
}

TEST(RegleValide, UneCategorieValide)
{
    Regle r = {};
    r.nb_categories = 1;
    EXPECT_TRUE(regleValide(&r));
}

TEST(RegleValide, ZeroMancheInvalide)
{
    Regle r = {};
    r.nb_categories = 1;           // pour que ce ne soit pas la cause de l'échec
    r.nb_manches = Borne{true, 0};
    EXPECT_FALSE(regleValide(&r));
}

TEST(RegleValide, PlancherSuperieurAuPlafondInvalide)
{
    Regle r = {};
    r.nb_categories = 1;
    r.score_min = Borne{true, 10};
    r.score_max = Borne{true, 5};
    EXPECT_FALSE(regleValide(&r));
}

TEST(RegleValide, ReglesExemple)
{
    EXPECT_TRUE(regleValide(&REGLE_BLACKJACK));
    EXPECT_TRUE(regleValide(&REGLE_BATAILLE));
    EXPECT_TRUE(regleValide(&REGLE_UNO));
    EXPECT_TRUE(regleValide(&REGLE_MILLE_BORNES));
    EXPECT_TRUE(regleValide(&REGLE_SEVEN_WONDERS));
    EXPECT_TRUE(regleValide(&REGLE_DOMINO));
    EXPECT_TRUE(regleValide(&REGLE_DOBBLE));
}
