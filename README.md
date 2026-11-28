# Gestion d'une clinique médicale

Application en C en ligne de commande pour gérer les tickets et l'orientation des patients d'une clinique. Les données sont enregistrées avec SQLite dans le fichier `clinique.db`, créé automatiquement au premier lancement.

## Fonctionnalités

- Enregistrer un patient (nom, âge, sexe) avec un numéro de ticket attribué automatiquement.
- Gérer une file d'attente (liste chaînée) des patients à orienter.
- Orienter le patient suivant : sortie, observation ou transfert.
- Placer les patients en observation dans l'un des 20 lits disponibles (le premier lit libre est attribué).
- Libérer un lit d'observation.
- Consulter l'historique de tous les patients et des statistiques.

## Menu

| Choix | Action |
| ----- | ------ |
| 0  | Quitter |
| 1  | Prendre un ticket |
| 2  | Recharger la liste d'observation depuis la base |
| 3  | Afficher l'historique de tous les patients |
| 4  | Orienter le prochain patient (1 : sortie, 2 : observation, 3 : transfert) |
| 5  | Nombre de patients sortis |
| 6  | Recharger la file d'attente depuis la base |
| 7  | Nombre de patients en observation |
| 8  | Nombre total de patients |
| 9  | Nombre de patients transmis |
| 10 | Afficher la liste d'observation avec les numéros de lit |
| 11 | Libérer un lit d'observation |

## Base de données

| Table | Rôle |
| ----- | ---- |
| `patiant` | Tous les patients : ticket, nom, âge, sexe, statut, lit |
| `lits_observation` | Lits occupés (1 à 20), un patient par lit |

Statuts possibles : `attente`, `observation`, `sorti`, `transmis`.

## Persistance

Les patients, leur statut et l'occupation des lits sont conservés dans `clinique.db` entre deux lancements. La file d'attente et la liste d'observation en mémoire sont reconstruites depuis la base (menus 6 et 2).

Les compteurs
## Licence

Ce projet est distribué sous licence GNU GPL v3. Voir le fichier [LICENSE](LICENSE) pour le texte complet.

SQLite, utilisé par ce projet, est dans le domaine public, ce qui est compatible avec la GPL.

## Auteur

Khaoua Youcef