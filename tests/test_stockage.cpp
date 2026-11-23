#include <gtest/gtest.h>
#include <cstdio>
#include <cstring>

extern "C" {
#include <stockage.h>
}

namespace {

const char *DB_TEST = "/tmp/test_assistant_jeu.db";

Partie creerPartieExemple() {
    Partie p;
    std::memset(&p, 0, sizeof(p));

    p.regle = REGLE_UNO;
    p.nb_joueurs = 2;

    std::snprintf(p.joueurs[0].nom, TAILLE_NOM, "Alice");
    p.joueurs[0].score = 45;
    p.joueurs[0].elimine = false;

    std::snprintf(p.joueurs[1].nom, TAILLE_NOM, "Bob");
    p.joueurs[1].score = 120;
    p.joueurs[1].elimine = true;

    p.historique.nb = 2;
    p.historique.saisies[0] = {0, 25, 20, false};
    p.historique.saisies[1] = {1, 50, 70, false};

    return p;
}

} // namespace

class StockageTest : public ::testing::Test {
protected:
    void SetUp() override { std::remove(DB_TEST); }
    void TearDown() override { std::remove(DB_TEST); }
};

TEST_F(StockageTest, SauvegardeEtChargementComplet) {
    Partie originale = creerPartieExemple();
    ASSERT_TRUE(sauvegarderPartie(DB_TEST, &originale));

    Partie chargee;
    ASSERT_TRUE(chargerPartie(DB_TEST, 1, &chargee));

    EXPECT_EQ(chargee.nb_joueurs, 2);
    EXPECT_EQ(chargee.regle.score_depart, originale.regle.score_depart);
    EXPECT_EQ(chargee.regle.cible.active, originale.regle.cible.active);
    EXPECT_EQ(chargee.regle.cible.valeur, originale.regle.cible.valeur);
    EXPECT_EQ(chargee.regle.plus_haut_gagne, originale.regle.plus_haut_gagne);

    EXPECT_STREQ(chargee.joueurs[0].nom, "Alice");
    EXPECT_EQ(chargee.joueurs[0].score, 45);
    EXPECT_FALSE(chargee.joueurs[0].elimine);

    EXPECT_STREQ(chargee.joueurs[1].nom, "Bob");
    EXPECT_EQ(chargee.joueurs[1].score, 120);
    EXPECT_TRUE(chargee.joueurs[1].elimine);

    ASSERT_EQ(chargee.historique.nb, 2);
    EXPECT_EQ(chargee.historique.saisies[0].indice_joueur, 0);
    EXPECT_EQ(chargee.historique.saisies[0].valeur, 25);
    EXPECT_EQ(chargee.historique.saisies[1].indice_joueur, 1);
    EXPECT_EQ(chargee.historique.saisies[1].ancien_score, 70);
}

TEST_F(StockageTest, ChargerPartieInexistanteRenvoieFalse) {
    Partie p;
    EXPECT_FALSE(chargerPartie(DB_TEST, 1, &p));

    Partie originale = creerPartieExemple();
    ASSERT_TRUE(sauvegarderPartie(DB_TEST, &originale));
    EXPECT_FALSE(chargerPartie(DB_TEST, 99, &p));
}

TEST_F(StockageTest, ListerPlusieursParties) {
    Partie p = creerPartieExemple();
    ASSERT_TRUE(sauvegarderPartie(DB_TEST, &p));
    p.nb_joueurs = 3;
    ASSERT_TRUE(sauvegarderPartie(DB_TEST, &p));
    ASSERT_TRUE(sauvegarderPartie(DB_TEST, &p));

    ResumePartie resumes[10];
    int n = listerParties(DB_TEST, resumes, 10);
    ASSERT_EQ(n, 3);
    EXPECT_EQ(resumes[0].id, 1);
    EXPECT_EQ(resumes[0].nb_joueurs, 2);
    EXPECT_GT(std::strlen(resumes[0].date), 0u);
    EXPECT_EQ(resumes[1].id, 2);
    EXPECT_EQ(resumes[1].nb_joueurs, 3);

    EXPECT_EQ(listerParties(DB_TEST, resumes, 2), 2);
}

TEST_F(StockageTest, ParametresInvalides) {
    Partie p = creerPartieExemple();
    ResumePartie resumes[5];

    EXPECT_FALSE(sauvegarderPartie(NULL, &p));
    EXPECT_FALSE(sauvegarderPartie(DB_TEST, NULL));
    EXPECT_FALSE(chargerPartie(DB_TEST, 1, NULL));
    EXPECT_EQ(listerParties(NULL, resumes, 5), -1);
}