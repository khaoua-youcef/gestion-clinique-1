#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DATA_BASE.h"

static bool colonne_existe(sqlite3 *db, const char *nom) {
    sqlite3_stmt *requete = NULL;
    bool trouve = false;

    if (sqlite3_prepare_v2(db, "PRAGMA table_info(patiant)", -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }

    while (sqlite3_step(requete) == SQLITE_ROW) {
        const char *nom_colonne = (const char *)sqlite3_column_text(requete, 1);
        if (nom_colonne != NULL && strcmp(nom_colonne, nom) == 0) {
            trouve = true;
            break;
        }
    }

    sqlite3_finalize(requete);
    return trouve;
}

bool cree_tble(sqlite3 *db) {
    const char *table_patients =
        "CREATE TABLE IF NOT EXISTS patiant("
        "tickets INTEGER PRIMARY KEY, nom TEXT, age INTEGER, sex TEXT,"
        "statut TEXT DEFAULT 'attente', lit INTEGER DEFAULT 0)";

    if (sqlite3_exec(db, table_patients, NULL, NULL, NULL) != SQLITE_OK) {
        return false;
    }

    if (!colonne_existe(db, "statut")) {
        if (sqlite3_exec(db, "ALTER TABLE patiant ADD COLUMN statut TEXT DEFAULT 'attente'", NULL, NULL, NULL) != SQLITE_OK) {
            return false;
        }
    }

    if (!colonne_existe(db, "lit")) {
        if (sqlite3_exec(db, "ALTER TABLE patiant ADD COLUMN lit INTEGER DEFAULT 0", NULL, NULL, NULL) != SQLITE_OK) {
            return false;
        }
    }

    const char *table_observation =
        "CREATE TABLE IF NOT EXISTS lits_observation("
        "lit INTEGER PRIMARY KEY CHECK(lit BETWEEN 1 AND 20),"
        "ticket INTEGER NOT NULL UNIQUE REFERENCES patiant(tickets))";

    if (sqlite3_exec(db, table_observation, NULL, NULL, NULL) != SQLITE_OK) {
        return false;
    }

    const char *copier_observations =
        "INSERT OR IGNORE INTO lits_observation(lit, ticket) "
        "SELECT lit, tickets FROM patiant "
        "WHERE statut='observation' AND lit BETWEEN 1 AND 20";

    if (sqlite3_exec(db, copier_observations, NULL, NULL, NULL) != SQLITE_OK) {
        return false;
    }

    return true;
}

bool ajouter_patient(sqlite3 *db, const patient *p, const char *statut, int lit) {
    sqlite3_stmt *requete = NULL;
    const char *sql = "INSERT INTO patiant(tickets, nom, age, sex, statut, lit) VALUES(?, ?, ?, ?, ?, ?)";

    if (sqlite3_prepare_v2(db, sql, -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(requete, 1, p->ticket);
    sqlite3_bind_text(requete, 2, p->nom, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(requete, 3, p->age);
    sqlite3_bind_text(requete, 4, p->sexe, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(requete, 5, statut, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(requete, 6, lit);

    bool ok = sqlite3_step(requete) == SQLITE_DONE;
    sqlite3_finalize(requete);
    return ok;
}

bool changer_statut_lit(sqlite3 *db, int ticket, const char *statut, int lit) {
    sqlite3_stmt *requete = NULL;
    const char *sql = "UPDATE patiant SET statut=?, lit=? WHERE tickets=?";

    if (sqlite3_prepare_v2(db, sql, -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(requete, 1, statut, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(requete, 2, lit);
    sqlite3_bind_int(requete, 3, ticket);

    bool ok = sqlite3_step(requete) == SQLITE_DONE && sqlite3_changes(db) == 1;
    sqlite3_finalize(requete);
    return ok;
}

bool afficher_historique(sqlite3 *db) {
    sqlite3_stmt *requete = NULL;
    const char *sql = "SELECT tickets, nom, age, sex, statut, lit FROM patiant ORDER BY tickets";

    if (sqlite3_prepare_v2(db, sql, -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }

    int nombre = 0;
    int resultat;
    while ((resultat = sqlite3_step(requete)) == SQLITE_ROW) {
        printf("Ticket %d | %s | %d ans | %s | %s | lit %d\n",
               sqlite3_column_int(requete, 0),
               (const char *)sqlite3_column_text(requete, 1),
               sqlite3_column_int(requete, 2),
               (const char *)sqlite3_column_text(requete, 3),
               (const char *)sqlite3_column_text(requete, 4),
               sqlite3_column_int(requete, 5));
        nombre++;
    }

    sqlite3_finalize(requete);
    if (resultat != SQLITE_DONE) {
        return false;
    }
    if (nombre == 0) {
        printf("Aucun patient dans l'historique.\n");
    }
    return true;
}

int nombre_statut(sqlite3 *db, const char *statut) {
    sqlite3_stmt *requete = NULL;
    int nombre = 0;

    if (sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM patiant WHERE statut=?", -1, &requete, NULL) == SQLITE_OK) {
        sqlite3_bind_text(requete, 1, statut, -1, SQLITE_TRANSIENT);
        if (sqlite3_step(requete) == SQLITE_ROW) {
            nombre = sqlite3_column_int(requete, 0);
        }
    }

    sqlite3_finalize(requete);
    return nombre;
}

int nombre_observations(sqlite3 *db) {
    sqlite3_stmt *requete = NULL;
    int nombre = 0;

    if (sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM lits_observation", -1, &requete, NULL) == SQLITE_OK &&
        sqlite3_step(requete) == SQLITE_ROW) {
        nombre = sqlite3_column_int(requete, 0);
    }

    sqlite3_finalize(requete);
    return nombre;
}

int nombre_total(sqlite3 *db) {
    sqlite3_stmt *requete = NULL;
    int nombre = 0;

    if (sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM patiant", -1, &requete, NULL) == SQLITE_OK &&
        sqlite3_step(requete) == SQLITE_ROW) {
        nombre = sqlite3_column_int(requete, 0);
    }

    sqlite3_finalize(requete);
    return nombre;
}

int prochain_numero_ticket(sqlite3 *db) {
    sqlite3_stmt *requete = NULL;
    int numero = 1;

    if (sqlite3_prepare_v2(db, "SELECT COALESCE(MAX(tickets), 0) + 1 FROM patiant", -1, &requete, NULL) == SQLITE_OK &&
        sqlite3_step(requete) == SQLITE_ROW) {
        numero = sqlite3_column_int(requete, 0);
    }

    sqlite3_finalize(requete);
    return numero;
}

bool vider_file_attente(sqlite3 *db) {
    return sqlite3_exec(db, "DELETE FROM patiant WHERE statut='attente'", NULL, NULL, NULL) == SQLITE_OK;
}

bool placer_observation(sqlite3 *db, int ticket, int *lit) {
    int numero_lit;
    sqlite3_stmt *requete = NULL;

    for (numero_lit = 1; numero_lit <= MAXLITS; numero_lit++) {
        if (sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM lits_observation WHERE lit=?", -1, &requete, NULL) != SQLITE_OK) {
            return false;
        }

        sqlite3_bind_int(requete, 1, numero_lit);
        int occupe = 1;
        if (sqlite3_step(requete) == SQLITE_ROW) {
            occupe = sqlite3_column_int(requete, 0);
        }
        sqlite3_finalize(requete);
        requete = NULL;

        if (occupe == 0) {
            break;
        }
    }

    if (numero_lit > MAXLITS) {
        return false;
    }

    const char *sql = "INSERT INTO lits_observation(lit, ticket) VALUES(?, ?)";
    if (sqlite3_prepare_v2(db, sql, -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_int(requete, 1, numero_lit);
    sqlite3_bind_int(requete, 2, ticket);
    bool ok = sqlite3_step(requete) == SQLITE_DONE;
    sqlite3_finalize(requete);

    if (!ok || !changer_statut_lit(db, ticket, "observation", numero_lit)) {
        sqlite3_prepare_v2(db, "DELETE FROM lits_observation WHERE lit=?", -1, &requete, NULL);
        if (requete != NULL) {
            sqlite3_bind_int(requete, 1, numero_lit);
            sqlite3_step(requete);
            sqlite3_finalize(requete);
        }
        return false;
    }

    *lit = numero_lit;
    return true;
}

bool liberer_lit(sqlite3 *db, int lit, int *ticket) {
    sqlite3_stmt *requete = NULL;

    if (lit < 1 || lit > MAXLITS) {
        return false;
    }

    if (sqlite3_prepare_v2(db, "SELECT ticket FROM lits_observation WHERE lit=?", -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_int(requete, 1, lit);
    if (sqlite3_step(requete) != SQLITE_ROW) {
        sqlite3_finalize(requete);
        return false;
    }
    *ticket = sqlite3_column_int(requete, 0);
    sqlite3_finalize(requete);

    if (!changer_statut_lit(db, *ticket, "sorti", 0)) {
        return false;
    }

    if (sqlite3_prepare_v2(db, "DELETE FROM lits_observation WHERE lit=?", -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_int(requete, 1, lit);
    bool ok = sqlite3_step(requete) == SQLITE_DONE;
    sqlite3_finalize(requete);
    return ok;
}

bool charger_file(sqlite3 *db, FileAttente *file) {
    sqlite3_stmt *requete = NULL;
    const char *sql = "SELECT tickets, nom, age, sex FROM patiant WHERE statut='attente' ORDER BY tickets";

    if (sqlite3_prepare_v2(db, sql, -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }

    int resultat;
    while ((resultat = sqlite3_step(requete)) == SQLITE_ROW) {
        node *nouveau = malloc(sizeof(*nouveau));
        if (nouveau == NULL) {
            sqlite3_finalize(requete);
            return false;
        }

        nouveau->record.ticket = sqlite3_column_int(requete, 0);
        snprintf(nouveau->record.nom, sizeof(nouveau->record.nom), "%s", (const char *)sqlite3_column_text(requete, 1));
        nouveau->record.age = sqlite3_column_int(requete, 2);
        snprintf(nouveau->record.sexe, sizeof(nouveau->record.sexe), "%s", (const char *)sqlite3_column_text(requete, 3));
        nouveau->next = NULL;

        if (file->fin == NULL) {
            file->debut = nouveau;
        } else {
            file->fin->next = nouveau;
        }
        file->fin = nouveau;
    }

    sqlite3_finalize(requete);
    return resultat == SQLITE_DONE;
}

bool charger_observations(sqlite3 *db, ListeObservation **liste) {
    sqlite3_stmt *requete = NULL;
    const char *sql =
        "SELECT p.tickets, p.nom, p.age, p.sex, o.lit "
        "FROM lits_observation o JOIN patiant p ON p.tickets=o.ticket ORDER BY o.lit";

    if (sqlite3_prepare_v2(db, sql, -1, &requete, NULL) != SQLITE_OK) {
        return false;
    }

    int resultat;
    while ((resultat = sqlite3_step(requete)) == SQLITE_ROW) {
        ListeObservation *nouveau = malloc(sizeof(*nouveau));
        if (nouveau == NULL) {
            sqlite3_finalize(requete);
            return false;
        }

        nouveau->record.ticket = sqlite3_column_int(requete, 0);
        snprintf(nouveau->record.nom, sizeof(nouveau->record.nom), "%s", (const char *)sqlite3_column_text(requete, 1));
        nouveau->record.age = sqlite3_column_int(requete, 2);
        snprintf(nouveau->record.sexe, sizeof(nouveau->record.sexe), "%s", (const char *)sqlite3_column_text(requete, 3));
        nouveau->numerolit = sqlite3_column_int(requete, 4);
        nouveau->next = *liste;
        *liste = nouveau;
    }

    sqlite3_finalize(requete);
    return resultat == SQLITE_DONE;
}
