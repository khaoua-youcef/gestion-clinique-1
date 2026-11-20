# Gestion d'une clinique médicale

Application en C en ligne de commande pour gérer les tickets et l'orientation des patients d'une clinique. Les données des patients sont enregistrées avec SQLite dans le fichier `clinique.db`.

## Fonctionnalités

- Enregistrer un patient avec son nom, son âge et son sexe.
- Attribuer automatiquement un numéro de ticket.
- Afficher les patients en attente.
- Orienter le patient suivant vers une sortie, une observation ou un transfert.
- Copier les patients orientés en observation dans une liste contenant leurs informations et leur numéro de lit.
- Limiter l'observation à 20 lits.
- Afficher le nombre de patients observés, sortis ou transmis pendant la session.

## Menu

| Choix | Action |
|---:|---|
| 1 | Prendre un ticket |
| 2 | Afficher les patients en attente |
| 3 | Orienter le prochain patient |
| 4 | Afficher la liste d'observation et les numéros de lit |
| 5 | Afficher le nombre de patients sortis pendant la session |
| 6 | Afficher le nombre de patients transmis pendant la session |
| 7 | Afficher le nombre de lits occupés |
| 8 | Afficher le total des patients sortis ou transmis pendant la session |
| 0 | Quitter |

Lors de l'orientation (choix 3), saisir `1` pour une sortie, `2` pour placer le patient en observation ou `3` pour le transférer.

## Organisation des fichiers

- `main.c` : menu, file d'attente et liste des patients en observation.
- `structures.h` : structures des patients, de la file et de la liste d'observation.
- `DATA_BASE.c` et `DATA_BASE.h` : création et accès à la base SQLite.
- `constantes.h` : tailles maximales et capacité des lits.
- `clinique.db` : base de données créée à l'exécution.

La base SQLite conserve les patients et leur statut. La file d'attente, la liste d'observation en mémoire et les compteurs de sorties/transferts sont propres à la session et repartent à zéro au redémarrage.

## Compilation

Avec GCC et la bibliothèque SQLite installée :

```sh
gcc main.c DATA_BASE.c -o clinique -lsqlite3
```

Puis lancer le programme :

```sh
./clinique
```

Sous Windows avec MinGW, l'exécutable produit peut être nommé `clinique.exe`.
