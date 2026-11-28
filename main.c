#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "DATA_BASE.h"

static void vider_ligne(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static void liberer_file(node *debut) {
    while (debut != NULL) {
        node *suivant = debut->next;
        free(debut);
        debut = suivant;
    }
}

static void afficher_observations(const ListeObservation *debut) {
    if (debut == NULL) {
        printf("Aucun patient dans cette liste.\n");
        return;
    }
    while (debut != NULL) {
        printf("Ticket %d | %s | %d ans | %s | numero de lit %d\n",
               debut->record.ticket, debut->record.nom, debut->record.age,
               debut->record.sexe, debut->numerolit);
        debut = debut->next;
    }
}

static void liberer_observations(ListeObservation *debut) {
    while (debut != NULL) {
        ListeObservation *suivant = debut->next;
        free(debut);
        debut = suivant;
    }
}

int main(void) {
    sqlite3 *db = NULL;
    FileAttente file = {NULL, NULL};
    ListeObservation *observations = NULL;
    int prochain_ticket, choix_menu;

    if (sqlite3_open("clinique.db", &db) != SQLITE_OK || !cree_tble(db)) {
        printf("Impossible d'ouvrir la base de donnees\n");
        if (db != NULL) sqlite3_close(db);
        return 1;
    }
    prochain_ticket = prochain_numero_ticket(db);

    do {
        printf("\nQue voulez-vous faire ?\n");
        printf("0-Arreter le programme\n1-Prendre un ticket\n2-Initialisation de la file d'observation\n");
        printf("3-Afficher la file d'attente (historique)\n4-Orienter vers le medecin\n");
        printf("5-Le nombre de patients sortis\n6-Initialiser la file d'attente\n");
        printf("7-Le nombre de patients observes\n8-Le nombre total de patients\n");
        printf("9-Le nombre de patients transmis\n10-Afficher la liste d'observation\n");
        printf("11-Liberer un lit d'observation\nChoix : ");
        if (scanf("%d", &choix_menu) != 1) { vider_ligne(); choix_menu = -1; continue; }
        vider_ligne();

        if (choix_menu == 1) {
            patient p;
            printf("Nom : ");
            if (scanf("%49s", p.nom) != 1) { vider_ligne(); continue; }
            printf("Age : ");
            if (scanf("%d", &p.age) != 1 || p.age < 0) { printf("Age invalide.\n"); vider_ligne(); continue; }
            printf("Sexe : ");
            if (scanf("%19s", p.sexe) != 1) { vider_ligne(); continue; }
            vider_ligne();
            p.ticket = prochain_ticket++;
            node *nouveau = malloc(sizeof(node));
            if (nouveau == NULL) { printf("Memoire insuffisante.\n"); continue; }
            nouveau->record = p;
            nouveau->next = NULL;
            if (!ajouter_patient(db, &p, "attente", 0)) { printf("Erreur SQLite.\n"); free(nouveau); continue; }
            if (file.fin == NULL) file.debut = nouveau;
            else file.fin->next = nouveau;
            file.fin = nouveau;
            printf("Ticket numero %d attribue a %s.\n", p.ticket, p.nom);
        } else if (choix_menu == 2) {
            liberer_observations(observations);
            observations = NULL;
            if (!charger_observations(db, &observations)) printf("Erreur d'initialisation de la file d'observation.\n");
            else printf("File d'observation initialisee.\n");
        } else if (choix_menu == 3) {
            if (!afficher_historique(db)) printf("Erreur de lecture SQLite.\n");
        } else if (choix_menu == 4) {
            if (file.debut == NULL) { printf("La file d'attente est vide.\n"); continue; }
            node *courant = file.debut;
            int reponse;
            printf("Patient %s (ticket %d) : 1-sortie, 2-observation, 3-transfert : ", courant->record.nom, courant->record.ticket);
            if (scanf("%d", &reponse) != 1) { vider_ligne(); continue; }
            vider_ligne();
            if (reponse < 1 || reponse > 3) { printf("Choix invalide.\n"); continue; }
            if (reponse == 2 && nombre_observations(db) >= MAXLITS) { printf("Les 20 lits sont occupes.\n"); continue; }
            ListeObservation *nouvelle_observation = NULL;
            if (reponse == 2) {
                nouvelle_observation = malloc(sizeof(*nouvelle_observation));
                if (nouvelle_observation == NULL) { printf("Memoire insuffisante.\n"); continue; }
                nouvelle_observation->record = courant->record;
            }
            int lit = 0;
            bool mise_a_jour = reponse == 2
                ? placer_observation(db, courant->record.ticket, &lit)
                : changer_statut_lit(db, courant->record.ticket, reponse == 1 ? "sorti" : "transmis", 0);
            if (!mise_a_jour) {
                printf("Erreur lors de la mise a jour SQLite.\n");
                free(nouvelle_observation);
                continue;
            }
            if (nouvelle_observation != NULL) {
                nouvelle_observation->numerolit = lit;
                nouvelle_observation->next = observations;
                observations = nouvelle_observation;
            }
            file.debut = courant->next;
            if (file.debut == NULL) file.fin = NULL;
            if (reponse == 1) printf("Patient sorti.\n");
            else if (reponse == 2) printf("Patient place au lit numero %d pour observation.\n", nouvelle_observation->numerolit);
            else printf("Patient transmis.\n");
            free(courant);
        } else if (choix_menu == 5) printf("Nombre de patients sortis : %d\n", nombre_statut(db, "sorti"));
        else if (choix_menu == 6) {
            liberer_file(file.debut);
            file.debut = file.fin = NULL;
            if (!vider_file_attente(db)) printf("Erreur lors de la reinitialisation de la file d'attente.\n");
            else {
                prochain_ticket = prochain_numero_ticket(db);
                printf("File d'attente vide. L'historique des patients traites est conserve.\n");
            }
        } else if (choix_menu == 7) printf("Nombre de patients observes : %d\n", nombre_observations(db));
        else if (choix_menu == 8) printf("Nombre total de patients : %d\n", nombre_total(db));
        else if (choix_menu == 9) printf("Nombre de patients transmis : %d\n", nombre_statut(db, "transmis"));
        else if (choix_menu == 10) afficher_observations(observations);
        else if (choix_menu == 11) {
            int lit, ticket;
            printf("Numero du lit a liberer (1-%d) : ", MAXLITS);
            if (scanf("%d", &lit) != 1) { vider_ligne(); continue; }
            vider_ligne();
            if (lit < 1 || lit > MAXLITS) { printf("Numero de lit invalide.\n"); continue; }
            if (!liberer_lit(db, lit, &ticket)) { printf("Ce lit est libre ou une erreur est survenue.\n"); continue; }
            liberer_observations(observations);
            observations = NULL;
            if (!charger_observations(db, &observations)) printf("Patient libere, mais erreur de rechargement de la liste.\n");
            else printf("Patient ticket %d libere du lit %d.\n", ticket, lit);
        }
        else if (choix_menu != 0) printf("Choix invalide.\n");
    } while (choix_menu != 0);

    liberer_file(file.debut);
    liberer_observations(observations);
    sqlite3_close(db);

    return 0;
}
