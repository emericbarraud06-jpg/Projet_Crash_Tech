# Projet_Crash_Tech

## Auteurs
* **BARRAUD Emeric**  `CRASH_DATA` et `PLACE_DU_MORT`
* **FLAMMANT Manon**  `AGE_DATA`
* **MORO Chloé**  `YEAR_DATA` et `YEAR_BONUS`


**CrashTech** est un programme en langage C permettant de consulter et d'analyser les accidents corporels de la route en France entre 2005 et 2024.


## Prérequis et arborescence

Le projet nécessite un environnement **Linux** équipé du compilateur `gcc` et de l'utilitaire `make`.

```text

├── Makefile
├── README.md
├── Rapport_de_Projet_SUP_C.pdf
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


## Compilation

À la racine du projet, exécuter dans le terminal :

```bash
make
```

Pour supprimer l'exécutable et les éventuels fichiers objets (`.o`) :

```bash
make clean
```


## Exécution

Le programme prend obligatoirement 2 arguments en ligne de commande (`<MODE>` et `<fichier.csv`). Lancer `./crashTech` sans arguments affiche le bandeau d'aide des commandes disponibles.

Ligne de commande à saisir avec les fichiers CSV dans le dossiers `fichiers/` :

```bash
./crashTech <MODE> fichiers/<fichier_csv_voulu>
```

Ou directement avec le chemin du fichier CSV s'il se trouve à la racine :

```bash
./crashTech <MODE> <fichier_csv_voulu>
```

### Modes disponibles
* `CRASH_DATA`
* `AGE_DATA`
* `YEAR_DATA`
* `PLACE_DU_MORT`
* `YEAR_BONUS`

### Fichiers CSV disponibles (dans le dossier `fichiers/`)
*(Les gros fichiers doivent être ajoutés manuellement dans ce dossier en raison de leur taille.)*
* `cy_crash_tech_small2_sorted-1.csv`
* `cy_crash_tech_small_sorted-2.csv`
* `cy_crash_tech_big_shuffled.csv`
* `cy_crash_tech_big_sorted.csv`


## Guide d'utilisation

### Nombre d'accidents par année (`YEAR_DATA`)
* Lancer le mode avec la commande : `./crashTech YEAR_DATA fichiers/<fichier_voulu>`
* Pour consulter le nombre d'accidents sur une année spécifique, écrire une année entre **2005** et **2024**.
* Appuyer sur **0** pour quitter.

### Statistiques annuelles avancées (`YEAR_BONUS`)
* Lancer le mode avec la commande : `./crashTech YEAR_BONUS fichiers/<fichier_voulu>`
* Appuyer sur **1** pour consulter la pire année en nombre d'accidents.
* Appuyer sur **2** pour consulter la meilleure année en nombre d'accidents.
* Appuyer sur **3** pour consulter la pire année en nombre de morts.
* Appuyer sur **4** pour consulter la meilleure année en nombre de morts.
* Appuyer sur **5** pour consulter la pire année en nombre de blessés.
* Appuyer sur **6** pour consulter la meilleure année en nombre de blessés.
* Appuyer sur **7** pour tout afficher.
* Appuyer sur **0** pour quitter.

### Pyramide des âges (`AGE_DATA`)
* Lancer le mode avec la commande : `./crashTech AGE_DATA fichiers/<fichier_voulu>`
* Appuyer sur **1** pour afficher la pyramide globale.
* Appuyer sur **2** pour afficher la pyramide par type d'usager, puis appuyer sur **1** pour le conducteur, **2** pour le passager ou **3** pour le piéton.
* Appuyer sur **3** pour afficher la pyramide par genre, puis appuyer sur **1** pour homme ou **2** pour femme.
* Appuyer sur **4** pour afficher la pyramide par genre et par type d'usager (ex. : femmes piétonnes).
* Appuyer sur **5** pour afficher le pourcentage de mort par age(conducteur/passager vs pieton).
* Appuyer sur **0** pour quitter.

* Pour les choix 1 à 4, sélectionner ensuite le mode d'affichage : 1 pour l'affichage âge par âge ou 2 pour le regroupement par tranches d'âge (Mineurs, Jeunes, Adultes, Seniors, Aînés).

### Données détaillées d'un accident (`CRASH_DATA`)
* Lancer le mode avec la commande : `./crashTech CRASH_DATA fichiers/<fichier_voulu>`
* Pour consulter un accident spécifique, écrire une année entre **2005** et **2024**, puis écrire son `collision_id`.
* Saisir **0** à l'invite de l'année pour quitter.

### Mortalité à la place passager avant (`PLACE_DU_MORT`)
* Lancer le mode avec la commande : `./crashTech PLACE_DU_MORT fichiers/<fichier_voulu>`
* Affiche directement le nombre et le pourcentage de passagers décédés à la place avant droite (« place du mort ») parmi l'ensemble des personnes décédées.
