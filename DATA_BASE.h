#ifndef DATA_BASE_H
#define DATA_BASE_H

#include <stdbool.h>
#include <sqlite3.h>
#include "structures.h"

bool cree_tble(sqlite3 *db);
bool ajouter_patient(sqlite3 *db, const patient *p, const char *statut, int lit);
bool afficher_patients(sqlite3 *db, const char *statut);
int nombre_observations(sqlite3 *db);
bool changer_statut(sqlite3 *db, int ticket, const char *statut);
int prochain_numero_ticket(sqlite3 *db);

#endif
