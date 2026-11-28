#ifndef DATA_BASE_H
#define DATA_BASE_H

#include <stdbool.h>
#include <sqlite3.h>
#include "structures.h"

bool cree_tble(sqlite3 *db);
bool ajouter_patient(sqlite3 *db, const patient *p, const char *statut, int lit);
bool afficher_historique(sqlite3 *db);
int nombre_observations(sqlite3 *db);
int nombre_statut(sqlite3 *db, const char *statut);
int nombre_total(sqlite3 *db);
bool placer_observation(sqlite3 *db, int ticket, int *lit);
bool liberer_lit(sqlite3 *db, int lit, int *ticket);
bool charger_file(sqlite3 *db, FileAttente *file);
bool charger_observations(sqlite3 *db, ListeObservation **observations);
bool changer_statut_lit(sqlite3 *db, int ticket, const char *statut, int lit);
int prochain_numero_ticket(sqlite3 *db);
bool vider_file_attente(sqlite3 *db);

#endif
