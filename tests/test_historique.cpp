#include <gtest/gtest.h>

#include <cstring>

extern "C" {
#include <historique.h>
//#include <partie.h>
}
/*
namespace {

// Règle de test : on part de 10, on est éliminé quand le score tombe à 0 ou moins.
Regle regleElimination()
{
    Regle r;
    std::memset(&r, 0, sizeof r);
    r.score_depart = 10;
    r.seuil_elimination.active = true;
    r.seuil_elimination.valeur = 0;
    r.si_depasse = DEPASSEMENT_ACCEPTE;
    r.plus_haut_gagne = true;
    r.nb_categories = 1;
    return r;
}

// Règle de test : plafond à 100, un dépassement est ramené à 100.
Regle reglePlafond()
{
    Regle r;
    std::memset(&r, 0, sizeof r);
    r.score_depart = 95;
    r.score_max.active = true;
    r.score_max.valeur = 100;
    r.si_depasse = DEPASSEMENT_PLAFONNE;
    r.plus_haut_gagne = true;
    r.nb_categories = 1;
    return r;
}

}
*/
// ---------- la pile seule ----------

TEST(Historique, PileVide)
{
    Historique h;
    Saisie s;
    initialiserHistorique(&h);

    EXPECT_FALSE(derniereSaisie(&h, &s));
    EXPECT_FALSE(retirerDerniereSaisie(&h));
    EXPECT_EQ(h.nb, 0);
}

TEST(Historique, EmpilerLireDepiler)
{
    Historique h;
    Saisie s;
    Saisie a = {0, 1, 10, false};
    Saisie b = {1, 2, 20, false};
    Saisie c = {0, 3, 11, false};
    initialiserHistorique(&h);

    ASSERT_TRUE(ajouterSaisie(&h, a));
    ASSERT_TRUE(ajouterSaisie(&h, b));
    ASSERT_TRUE(ajouterSaisie(&h, c));

    ASSERT_TRUE(derniereSaisie(&h, &s));
    EXPECT_EQ(s.valeur, 3);            // le sommet est la dernière ajoutée
    EXPECT_EQ(h.nb, 3);                // lire ne retire rien

    ASSERT_TRUE(retirerDerniereSaisie(&h));
    ASSERT_TRUE(derniereSaisie(&h, &s));
    EXPECT_EQ(s.valeur, 2);            // la précédente est devenue le sommet
    EXPECT_EQ(h.nb, 2);
}

TEST(Historique, PilePleineRefuseLaSaisieSuivante)
{
    Historique h;
    Saisie a = {0, 1, 10, false};
    initialiserHistorique(&h);

    for (int i = 0; i < MAX_SAISIES; i++) {
        ASSERT_TRUE(ajouterSaisie(&h, a));
    }
    EXPECT_FALSE(ajouterSaisie(&h, a));
    EXPECT_EQ(h.nb, MAX_SAISIES);
}

// ---------- l'annulation sur une vraie Partie ----------
/*
TEST(Annulation, LeScoreRevientALAncienScore)
{
    Partie p;
    Regle r = regleElimination();
    ASSERT_TRUE(creerPartie(&p, &r));   // si false : regleValide refuse ma règle de test, voir regle.c
    ASSERT_TRUE(ajouterJoueur(&p, "Alice"));

    ASSERT_TRUE(saisirPoints(&p, 0, 4));
    EXPECT_EQ(p.joueurs[0].score, 14);

    ASSERT_TRUE(annulerDerniereSaisie(&p));
    EXPECT_EQ(p.joueurs[0].score, 10);
    EXPECT_EQ(p.historique.nb, 0);
}

TEST(Annulation, RienAAnnulerRenvoieFalse)
{
    Partie p;
    Regle r = regleElimination();
    ASSERT_TRUE(creerPartie(&p, &r));
    ASSERT_TRUE(ajouterJoueur(&p, "Alice"));

    EXPECT_FALSE(annulerDerniereSaisie(&p));
}

TEST(Annulation, UnJoueurElimineRevientEnJeu)
{
    Partie p;
    Regle r = regleElimination();
    ASSERT_TRUE(creerPartie(&p, &r));
    ASSERT_TRUE(ajouterJoueur(&p, "Alice"));
    ASSERT_TRUE(ajouterJoueur(&p, "Bob"));

    ASSERT_TRUE(saisirPoints(&p, 1, -10));   // 10 - 10 = 0 : Bob est éliminé
    EXPECT_TRUE(p.joueurs[1].elimine);

    ASSERT_TRUE(annulerDerniereSaisie(&p));
    EXPECT_FALSE(p.joueurs[1].elimine);
    EXPECT_EQ(p.joueurs[1].score, 10);
}

TEST(Annulation, AnnulerDeuxFoisAnnuleLesDeuxDernieres)
{
    Partie p;
    Regle r = regleElimination();
    ASSERT_TRUE(creerPartie(&p, &r));
    ASSERT_TRUE(ajouterJoueur(&p, "Alice"));

    ASSERT_TRUE(saisirPoints(&p, 0, 1));
    ASSERT_TRUE(saisirPoints(&p, 0, 2));
    EXPECT_EQ(p.joueurs[0].score, 13);

    ASSERT_TRUE(annulerDerniereSaisie(&p));
    EXPECT_EQ(p.joueurs[0].score, 11);       // la saisie « 2 » est annulée en premier
    ASSERT_TRUE(annulerDerniereSaisie(&p));
    EXPECT_EQ(p.joueurs[0].score, 10);       // puis la saisie « 1 »
}

TEST(Annulation, ScorePlafonneEstRestaureEtPasSoustrait)
{
    Partie p;
    Regle r = reglePlafond();
    ASSERT_TRUE(creerPartie(&p, &r));
    ASSERT_TRUE(ajouterJoueur(&p, "Zoe"));

    ASSERT_TRUE(saisirPoints(&p, 0, 20));    // 95 + 20 = 115, ramené à 100
    EXPECT_EQ(p.joueurs[0].score, 100);

    ASSERT_TRUE(annulerDerniereSaisie(&p));
    EXPECT_EQ(p.joueurs[0].score, 95);       // et pas 100 - 20 = 80
}
EOF */