#include <gtest/gtest.h>

extern "C" {
#include <regle.h>
}

// premiers tests pour verifier que la chaine CMake + GoogleTest marche
// (les autres tests de regle.c viennent ensuite)

TEST(AppliquerSaisie, CumulSimple) {
    Regle r = {};
    int nouveau = 0;
    EXPECT_TRUE(appliquerSaisie(&r, 10, 5, &nouveau));
    EXPECT_EQ(nouveau, 15);
}

TEST(AppliquerSaisie, PlafondDepasseRefuse) {
    Regle r = {};
    r.score_max = Borne{true, 21};
    r.si_depasse = DEPASSEMENT_REFUSE;
    int nouveau = 999;
    EXPECT_FALSE(appliquerSaisie(&r, 18, 5, &nouveau));
    EXPECT_EQ(nouveau, 999);
}
