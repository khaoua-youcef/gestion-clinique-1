# Gestion d'une clinique

Petit projet en C pour gérer les tickets des patients, leur passage chez le médecin et les patients en observation. Les informations sont gardées dans la base SQLite `clinique.db`.

## Fonctionnement

- Un patient reçoit un ticket quand il arrive.
- Les patients en attente sont gardés dans une file.
- Le médecin peut faire sortir un patient, le placer en observation ou le transférer.
- Les lits d'observation sont enregistrés dans la table `lits_observation`. Il y a 20 lits, numérotés de 1 à 20.
- Quand un lit est libéré, le patient correspondant est marqué comme sorti.

## Menu

| Choix | Action |
|---:|---|
| 0 | Arrêter le programme |
| 1 | Prendre un ticket |
| 2 | Charger les patients en observation depuis la base |
| 3 | Afficher l'historique des patients |
| 4 | Orienter le prochain patient |
| 5 | Compter les patients sortis |
| 6 | Charger la file d'attente depuis la base |
| 7 | Compter les patients en observation |
| 8 | Compter tous les patients |
| 9 | Compter les patients transmis |
| 10 | Afficher la liste d'observation |
| 11 | Libérer un lit en donnant son numéro |

Au choix 4, entrer `1` pour faire sortir le patient, `2` pour le placer en observation ou `3` pour le transférer. Les choix 2 et 6 rechargent les listes depuis la base de données.

## Fichiers principaux

- `main.c` contient le menu et les actions du programme.
- `DATA_BASE.c` et `DATA_BASE.h` gèrent les échanges avec SQLite.
- `structures.h` contient les structures utilisées pour les patients et les listes.
- `constantes.h` contient les tailles maximales, dont la limite de 20 lits.
- `clinique.db` contient les données sauvegardées.

## Compilation

Avec GCC et SQLite installés :

```sh
gcc main.c DATA_BASE.c -o clinique -lsqlite3
```

Puis lancer le programme :

```sh
./clinique
```

## Licence

Ce projet est distribué sous la licence GNU General Public License, version 3 (GPL-3.0-only). Le texte complet se trouve dans le fichier `LICENSE`.
