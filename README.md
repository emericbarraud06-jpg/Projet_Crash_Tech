# Projet_Crash_Tech

## Auteurs :
* **FLAMMANT Manon** 'AGE-DATA'
* **...     Chloé**  'YEAR_DATA' ET 'YEAR_BONUS'
* **BARRAUD Emeric** 'CRASH_DATA'


Crash_Tech est un fichier qui permet de consulter les accidents entre 2005 et 2024.

## Prérequis et arborescence :

Le projet nécessite un environnement Linux équipé du compilateur gcc et de l'utilitaire make.
```text
├── Makefile
├── README.md
├── include/
│   ├── age_data.h
│   ├── crash_data.h
│   └── year_data.h
├── src/
│   ├── main.c
│   ├── age_data.c
│   ├── crash_data.c
│   ├── crash_execution-lecture.c
│   └── year_data.c
└── fichiers/
    ├── cy_crash_tech_small2_sorted-1.csv
    ├── cy_crash_tech_small_sorted-2.csv
    ├── cy_crash_tech_big_shuffled.csv
    └── cy_crash_tech_big_sorted.csv
```

- Pour faire fonctionner le projet, utiliser le makefile avec "make" dans le terminale
- ligne de commande à saisir : ./crashTech [MODE] fichiers/[fichier csv voulu]
  
  Mode possible :
  - CRASH_DATA
  - AGE_DATA
  - YEAR_DATA
  - PLACE_DU_MORT
  - YEAR_BONUS
  
  Fichier possible :
  - cy_crash_tech_small2_sorted-1.csv
  - cy_crash_tech_small_sorted-2.csv
  - cy_crash_tech_big_shuffled.csv
  - cy_crash_tech_big_sorted.csv

Nombre d'accidents par année : 

- Pour consulter le nombre d'accidents par année, utiliser la commande ./crashTech YEAR_DATA data.csv
- Pour consulter le nombre d'accidents sur une année spécifique, écrire une année entre 2005 et 2024

Menu YEAR_BONUS :
  - Si vous voulez consulter le menu YEAR_BONUS, utiliser la commande ./crashTech YEAR_BONUS data.csv
  - Pour consulter la pire année en nombre d'accidents par année, appuyer sur 1
  - Pour consulter la meilleure année en nombre d'accidents par année, appuyer sur 2
  - Pour consulter la pire année en nombre de morts par année, appuyer sur 3
  - Pour consulter la meilleure année en nombre de morts par année, appuyer sur 4
  - Pour consulter la pire année en nombre de blessés par année, appuyer sur 5
  - Pour consulter la meilleure année en nombre de blessés par année, appuyer sur 6
  - Pour tout afficher, appuyer sur 7
  - Pour quitter, appuyer sur 0

Pyramide des âges :
  
- Pour consulter la pyramide des âges, utiliser la commande ./crashTech AGE_DATA data.csv
- Pour afficher la pyramide globale, appuyer sur 1
- Pour afficher la pyramide par type d'usager, appuyer sur 2. Une fois appuyé sur 2, appuyer sur 1 pour le conducteur, 2 pour le passager ou 3 pour le piéton
- Pour afficher la pyramide par genre, appuyer sur 3. Une fois appuyé sur 3, appuyer sur 1 pour homme ou 2 pour femme
- Pour afficher la pyramide par genre et par type d'usager (ex: femmes piétonnes), appuyer sur 4.
- Pour quitter, appuyer sur 0

Données liées à un accident :
  
- Pour consulter les données liées à un accident, utiliser la commande ./crashTech CRASH_DATA data.csv
- Pour consulter un accident spécifique, écrire une année entre 2005 et 2024 puis écrire son collision_id
- Pour quitter, appuyer sur 0

Place du mort :

- Pour consulter le nombre total de personnes décédées dans un accident, utiliser la commande ./crashTech PLACE_DU_MORT data.csv
