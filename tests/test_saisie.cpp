#include <gtest/gtest.h>

extern "C" 
{
#include <saisie.h>
}

TEST(convertirEntier, Nombres)
{
    int n = 0;
    EXPECT_TRUE(convertirEntier( "12", &n));
    EXPECT_EQ(n, 12);

    EXPECT_TRUE(convertirEntier("-5", &n));
    EXPECT_EQ(n, -5);

    EXPECT_TRUE(convertirEntier("12\n", &n));
    EXPECT_EQ(n, 12);
}

TEST(convertirEntier, Lettres)
{
    int n = 999;
    EXPECT_FALSE(convertirEntier ("abc", &n));
    EXPECT_EQ(n, 999);

    EXPECT_FALSE(convertirEntier ("12abc", &n) );
    EXPECT_EQ(n, 999);

    EXPECT_FALSE(convertirEntier ("", &n ));
    EXPECT_EQ(n, 999);
}

