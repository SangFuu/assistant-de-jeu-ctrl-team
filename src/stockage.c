#include <stockage.h>
#include <sqlite3.h>
#include <stdio.h>
#include <string.h>

static bool initialiserTables(sqlite3 *db) {
    const char *sql =
        "PRAGMA foreign_keys = ON;"
        "CREATE TABLE IF NOT EXISTS parties ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  date_sauvegarde TEXT NOT NULL DEFAULT (strftime('%Y-%m-%d %H:%M:%S', 'now', 'localtime')),"
        "  nb_joueurs INTEGER NOT NULL,"
        "  score_depart INTEGER NOT NULL,"
        "  saisie_min_active INTEGER NOT NULL,"
        "  saisie_min_valeur INTEGER NOT NULL,"
        "  saisie_max_active INTEGER NOT NULL,"
        "  saisie_max_valeur INTEGER NOT NULL,"
        "  score_min_active INTEGER NOT NULL,"
        "  score_min_valeur INTEGER NOT NULL,"
        "  score_max_active INTEGER NOT NULL,"
        "  score_max_valeur INTEGER NOT NULL,"
        "  si_depasse INTEGER NOT NULL,"
        "  cible_active INTEGER NOT NULL,"
        "  cible_valeur INTEGER NOT NULL,"
        "  seuil_elim_active INTEGER NOT NULL,"
        "  seuil_elim_valeur INTEGER NOT NULL,"
        "  nb_manches_active INTEGER NOT NULL,"
        "  nb_manches_valeur INTEGER NOT NULL,"
        "  plus_haut_gagne INTEGER NOT NULL,"
        "  nb_categories INTEGER NOT NULL"
        ");"
        "CREATE TABLE IF NOT EXISTS joueurs ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  partie_id INTEGER NOT NULL,"
        "  indice INTEGER NOT NULL,"
        "  nom TEXT NOT NULL,"
        "  score INTEGER NOT NULL,"
        "  elimine INTEGER NOT NULL,"
        "  FOREIGN KEY(partie_id) REFERENCES parties(id) ON DELETE CASCADE"
        ");"
        "CREATE TABLE IF NOT EXISTS saisies ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  partie_id INTEGER NOT NULL,"
        "  ordre INTEGER NOT NULL,"
        "  indice_joueur INTEGER NOT NULL,"
        "  valeur INTEGER NOT NULL,"
        "  ancien_score INTEGER NOT NULL,"
        "  ancien_elimine INTEGER NOT NULL,"
        "  FOREIGN KEY(partie_id) REFERENCES parties(id) ON DELETE CASCADE"
        ");";

    return sqlite3_exec(db, sql, NULL, NULL, NULL) == SQLITE_OK;
}

bool sauvegarderPartie(const char *fichier_bd, const Partie *p) {
    if (fichier_bd == NULL || fichier_bd[0] == '\0' || p == NULL) {
        return false;
    }
    if (p->nb_joueurs < 0 || p->nb_joueurs > MAX_JOUEURS ||
        p->historique.nb < 0 || p->historique.nb > MAX_SAISIES) {
        return false;
    }

    sqlite3 *db = NULL;
    if (sqlite3_open(fichier_bd, &db) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    if (!initialiserTables(db) ||
        sqlite3_exec(db, "BEGIN TRANSACTION;", NULL, NULL, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    const char *sql_partie =
        "INSERT INTO parties ("
        "  nb_joueurs, score_depart,"
        "  saisie_min_active, saisie_min_valeur,"
        "  saisie_max_active, saisie_max_valeur,"
        "  score_min_active, score_min_valeur,"
        "  score_max_active, score_max_valeur,"
        "  si_depasse,"
        "  cible_active, cible_valeur,"
        "  seuil_elim_active, seuil_elim_valeur,"
        "  nb_manches_active, nb_manches_valeur,"
        "  plus_haut_gagne, nb_categories"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql_partie, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    const Regle *r = &p->regle;
    sqlite3_bind_int(stmt, 1, p->nb_joueurs);
    sqlite3_bind_int(stmt, 2, r->score_depart);
    sqlite3_bind_int(stmt, 3, r->saisie_min.active ? 1 : 0);
    sqlite3_bind_int(stmt, 4, r->saisie_min.valeur);
    sqlite3_bind_int(stmt, 5, r->saisie_max.active ? 1 : 0);
    sqlite3_bind_int(stmt, 6, r->saisie_max.valeur);
    sqlite3_bind_int(stmt, 7, r->score_min.active ? 1 : 0);
    sqlite3_bind_int(stmt, 8, r->score_min.valeur);
    sqlite3_bind_int(stmt, 9, r->score_max.active ? 1 : 0);
    sqlite3_bind_int(stmt, 10, r->score_max.valeur);
    sqlite3_bind_int(stmt, 11, (int)r->si_depasse);
    sqlite3_bind_int(stmt, 12, r->cible.active ? 1 : 0);
    sqlite3_bind_int(stmt, 13, r->cible.valeur);
    sqlite3_bind_int(stmt, 14, r->seuil_elimination.active ? 1 : 0);
    sqlite3_bind_int(stmt, 15, r->seuil_elimination.valeur);
    sqlite3_bind_int(stmt, 16, r->nb_manches.active ? 1 : 0);
    sqlite3_bind_int(stmt, 17, r->nb_manches.valeur);
    sqlite3_bind_int(stmt, 18, r->plus_haut_gagne ? 1 : 0);
    sqlite3_bind_int(stmt, 19, r->nb_categories);

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    if (!ok) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    sqlite3_int64 partie_id = sqlite3_last_insert_rowid(db);

    const char *sql_joueur =
        "INSERT INTO joueurs (partie_id, indice, nom, score, elimine) "
        "VALUES (?, ?, ?, ?, ?);";
    if (sqlite3_prepare_v2(db, sql_joueur, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    for (int i = 0; i < p->nb_joueurs; i++) {
        sqlite3_reset(stmt);
        sqlite3_bind_int64(stmt, 1, partie_id);
        sqlite3_bind_int(stmt, 2, i);
        sqlite3_bind_text(stmt, 3, p->joueurs[i].nom, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 4, p->joueurs[i].score);
        sqlite3_bind_int(stmt, 5, p->joueurs[i].elimine ? 1 : 0);
        if (sqlite3_step(stmt) != SQLITE_DONE) {
            ok = false;
            break;
        }
    }
    sqlite3_finalize(stmt);
    if (!ok) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    const char *sql_saisie =
        "INSERT INTO saisies (partie_id, ordre, indice_joueur, valeur, ancien_score, ancien_elimine) "
        "VALUES (?, ?, ?, ?, ?, ?);";
    if (sqlite3_prepare_v2(db, sql_saisie, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    for (int i = 0; i < p->historique.nb; i++) {
        const Saisie *s = &p->historique.saisies[i];
        sqlite3_reset(stmt);
        sqlite3_bind_int64(stmt, 1, partie_id);
        sqlite3_bind_int(stmt, 2, i);
        sqlite3_bind_int(stmt, 3, s->indice_joueur);
        sqlite3_bind_int(stmt, 4, s->valeur);
        sqlite3_bind_int(stmt, 5, s->ancien_score);
        sqlite3_bind_int(stmt, 6, s->ancien_elimine ? 1 : 0);
        if (sqlite3_step(stmt) != SQLITE_DONE) {
            ok = false;
            break;
        }
    }
    sqlite3_finalize(stmt);

    if (!ok || sqlite3_exec(db, "COMMIT;", NULL, NULL, NULL) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

bool chargerPartie(const char *fichier_bd, int id_partie, Partie *p) {
    if (fichier_bd == NULL || fichier_bd[0] == '\0' || p == NULL || id_partie <= 0) {
        return false;
    }

    sqlite3 *db = NULL;
    if (sqlite3_open_v2(fichier_bd, &db, SQLITE_OPEN_READONLY, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    const char *sql_partie =
        "SELECT nb_joueurs, score_depart,"
        "  saisie_min_active, saisie_min_valeur,"
        "  saisie_max_active, saisie_max_valeur,"
        "  score_min_active, score_min_valeur,"
        "  score_max_active, score_max_valeur,"
        "  si_depasse,"
        "  cible_active, cible_valeur,"
        "  seuil_elim_active, seuil_elim_valeur,"
        "  nb_manches_active, nb_manches_valeur,"
        "  plus_haut_gagne, nb_categories "
        "FROM parties WHERE id = ?;";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql_partie, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    sqlite3_bind_int(stmt, 1, id_partie);
    if (sqlite3_step(stmt) != SQLITE_ROW) {
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return false;
    }

    memset(p, 0, sizeof(*p));
    p->nb_joueurs = sqlite3_column_int(stmt, 0);
    if (p->nb_joueurs < 0 || p->nb_joueurs > MAX_JOUEURS) {
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return false;
    }

    p->regle.score_depart             = sqlite3_column_int(stmt, 1);
    p->regle.saisie_min.active        = sqlite3_column_int(stmt, 2) != 0;
    p->regle.saisie_min.valeur        = sqlite3_column_int(stmt, 3);
    p->regle.saisie_max.active        = sqlite3_column_int(stmt, 4) != 0;
    p->regle.saisie_max.valeur        = sqlite3_column_int(stmt, 5);
    p->regle.score_min.active         = sqlite3_column_int(stmt, 6) != 0;
    p->regle.score_min.valeur         = sqlite3_column_int(stmt, 7);
    p->regle.score_max.active         = sqlite3_column_int(stmt, 8) != 0;
    p->regle.score_max.valeur         = sqlite3_column_int(stmt, 9);
    p->regle.si_depasse               = (Depassement)sqlite3_column_int(stmt, 10);
    p->regle.cible.active             = sqlite3_column_int(stmt, 11) != 0;
    p->regle.cible.valeur             = sqlite3_column_int(stmt, 12);
    p->regle.seuil_elimination.active = sqlite3_column_int(stmt, 13) != 0;
    p->regle.seuil_elimination.valeur = sqlite3_column_int(stmt, 14);
    p->regle.nb_manches.active        = sqlite3_column_int(stmt, 15) != 0;
    p->regle.nb_manches.valeur        = sqlite3_column_int(stmt, 16);
    p->regle.plus_haut_gagne          = sqlite3_column_int(stmt, 17) != 0;
    p->regle.nb_categories            = sqlite3_column_int(stmt, 18);
    sqlite3_finalize(stmt);

    const char *sql_joueurs =
        "SELECT indice, nom, score, elimine FROM joueurs "
        "WHERE partie_id = ? ORDER BY indice ASC;";
    if (sqlite3_prepare_v2(db, sql_joueurs, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    sqlite3_bind_int(stmt, 1, id_partie);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int idx = sqlite3_column_int(stmt, 0);
        if (idx >= 0 && idx < MAX_JOUEURS) {
            const unsigned char *nom = sqlite3_column_text(stmt, 1);
            snprintf(p->joueurs[idx].nom, TAILLE_NOM, "%s", nom ? (const char *)nom : "");
            p->joueurs[idx].score = sqlite3_column_int(stmt, 2);
            p->joueurs[idx].elimine = sqlite3_column_int(stmt, 3) != 0;
        }
    }
    sqlite3_finalize(stmt);

    const char *sql_saisies =
        "SELECT indice_joueur, valeur, ancien_score, ancien_elimine FROM saisies "
        "WHERE partie_id = ? ORDER BY ordre ASC;";
    if (sqlite3_prepare_v2(db, sql_saisies, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    sqlite3_bind_int(stmt, 1, id_partie);
    int nb_saisies = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && nb_saisies < MAX_SAISIES) {
        Saisie *s = &p->historique.saisies[nb_saisies++];
        s->indice_joueur  = sqlite3_column_int(stmt, 0);
        s->valeur         = sqlite3_column_int(stmt, 1);
        s->ancien_score   = sqlite3_column_int(stmt, 2);
        s->ancien_elimine = sqlite3_column_int(stmt, 3) != 0;
    }
    p->historique.nb = nb_saisies;
    sqlite3_finalize(stmt);

    sqlite3_close(db);
    return true;
}

int listerParties(const char *fichier_bd, ResumePartie parties[], int max) {
    if (fichier_bd == NULL || fichier_bd[0] == '\0' || parties == NULL || max < 0) {
        return -1;
    }
    if (max == 0) {
        return 0;
    }

    sqlite3 *db = NULL;
    if (sqlite3_open(fichier_bd, &db) != SQLITE_OK) {
        sqlite3_close(db);
        return -1;
    }

    if (!initialiserTables(db)) {
        sqlite3_close(db);
        return -1;
    }

    const char *sql =
        "SELECT id, date_sauvegarde, nb_joueurs FROM parties ORDER BY id ASC LIMIT ?;";
    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return -1;
    }

    sqlite3_bind_int(stmt, 1, max);
    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max) {
        parties[count].id = sqlite3_column_int(stmt, 0);
        const unsigned char *date = sqlite3_column_text(stmt, 1);
        snprintf(parties[count].date, sizeof(parties[count].date), "%s",
                 date ? (const char *)date : "");
        parties[count].nb_joueurs = sqlite3_column_int(stmt, 2);
        count++;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return count;
}