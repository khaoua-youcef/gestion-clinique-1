#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    int prochain_ticket, choix_menu, sortis = 0, transmis = 0;

    if (sqlite3_open("clinique.db", &db) != SQLITE_OK || !cree_tble(db)) {
        printf("Impossible d'ouvrir la base de donnees\n");
        if (db != NULL) sqlite3_close(db);
        return 1;
    }
    prochain_ticket = prochain_numero_ticket(db);

    do {
        printf("\n--- Gestion du cabinet medical ---\n");
        printf("1. Prendre un ticket\n2. Afficher la file d'attente\n3. Orienter le prochain patient\n");
        printf("4. Afficher les patients en observation\n5. Nombre de patients sortis\n6. Nombre de patients transmis\n");
        printf("7. Nombre de patients en observation\n8. Nombre total de patients traites\n0. Quitter\nChoix : ");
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
            if (!afficher_patients(db, "attente")) printf("Erreur de lecture SQLite.\n");
        } else if (choix_menu == 3) {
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
                nouvelle_observation->numerolit = nombre_observations(db) + 1;
                nouvelle_observation->next = observations;
            }
            if (!changer_statut(db, courant->record.ticket, reponse == 1 ? "sorti" : reponse == 2 ? "observation" : "transmis")) {
                printf("Erreur lors de la mise a jour SQLite.\n");
                free(nouvelle_observation);
                continue;
            }
            if (nouvelle_observation != NULL) observations = nouvelle_observation;
            file.debut = courant->next;
            if (file.debut == NULL) file.fin = NULL;
            if (reponse == 1) { sortis++; printf("Patient sorti.\n"); }
            else if (reponse == 2) printf("Patient place au lit numero %d pour observation.\n", nouvelle_observation->numerolit);
            else { transmis++; printf("Patient transmis.\n"); }
            free(courant);
        } else if (choix_menu == 4) {
            afficher_observations(observations);
        } else if (choix_menu == 5) printf("Patients sortis pendant cette session : %d\n", sortis);
        else if (choix_menu == 6) printf("Patients transmis pendant cette session : %d\n", transmis);
        else if (choix_menu == 7) printf("Lits occupes : %d/%d\n", nombre_observations(db), MAXLITS);
        else if (choix_menu == 8) printf("Patients traites pendant cette session : %d\n", sortis + transmis);
        else if (choix_menu != 0) printf("Choix invalide.\n");
    } while (choix_menu != 0);

    liberer_file(file.debut);
    liberer_observations(observations);
    sqlite3_close(db);
    printf("Au revoir.\n");
    return 0;
}
