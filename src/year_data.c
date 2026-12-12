#include "year_data.h"
#include "crash_data.h"  //pour les fonctions decouper colonnes et texte vers int (Emeric)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_ID 2000000

// Fonction pour charger et analyser les données du fichier CSV
// Ici on veut charger les données pour consulter les accidents par année
int charger_Donnees_annee(char* nom_fichier, AnneeAccident* donnees) { 
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Ouverture du fichier impossible\n");
        printf("code d'erreur = %d \n", errno);
        printf("Message d'erreur = %s \n", strerror(errno));
        return 0;
    }

    // Initialisation des 20 années (2005 à 2024)
    for (int i = 0; i < 20; i++) {
        donnees[i].annee = 2005 + i;
        donnees[i].nbaccident = 0;
        donnees[i].nbvictimes.indemme = 0;
        donnees[i].nbvictimes.mort = 0;
        donnees[i].nbvictimes.blessegrave = 0;
        donnees[i].nbvictimes.blesseleger = 0;
    }

    // Tableau simple (20 années x 2 000 000 IDs) mis à 0 pour ne pas compter 2 fois le même accident
    char *vus = calloc(20 * MAX_ID, 1); // Ici calloc est utilisé pour ne pas compter 2 fois le même accident
    if (vus == NULL) {
        fclose(fichier);
        return 0;
    }

    char ligne[1024];
    char *colonnes[9];

    // Ignorer la ligne d'en-tête du fichier CSV
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        free(vus);
        fclose(fichier);
        return 0;
    }

    // Lecture ligne par ligne
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        if (ligne[0] == '\n' || ligne[0] == '\r' || ligne[0] == '\0') {
            continue;
        }

        // Colonnes : 0=annee, 1=id_accident, 2=vehicule, 3=emplacement, 4=usager, 5=gravite
        if (decouper_colonnes(ligne, colonnes, 9) < 6) { // Decoupe les infos de la ligne et range les infos dans colonnes[]
            continue;     // Interompt la ligne en cours si elle a un probleme (moins que les 6 colonnes )
        }

        //Renvoi a la fonction de crash data pour convertir les données qu'on a recupérer precedemment en char pour les transformer en int 
        int anneeLue = texte_vers_int(colonnes[0]);
        int idAccident = texte_vers_int(colonnes[1]);
        int graviteLue = texte_vers_int(colonnes[5]);

        int idx = anneeLue - 2005;  // Ici l'accident commence en 2005
        if (idx >= 0 && idx < 20) {
            // On compte l'accident une seule fois
            if (idAccident >= 0 && idAccident < MAX_ID && vus[idx * MAX_ID + idAccident] == 0) {
                vus[idx * MAX_ID + idAccident] = 1;
                donnees[idx].nbaccident++;
            }

            // Comptage selon la sévérité
            if (graviteLue == 1) {
                donnees[idx].nbvictimes.indemme++; // On compte le nombre de victimes indemmes
            } else if (graviteLue == 2) {
                donnees[idx].nbvictimes.mort++; // On compte le nombre de morts
            } else if (graviteLue == 3) {
                donnees[idx].nbvictimes.blessegrave++; // On compte le nombre de victimes gravement blessées
            } else if (graviteLue == 4) {
                donnees[idx].nbvictimes.blesseleger++; // On compte le nombre de victimes légèrement blessées
            }
        }
    }

    free(vus);
    fclose(fichier);
    return 1;
}

// Fonction d'affichage des résultats
void nombre_de_victimes(AnneeAccident x) {
    int total = x.nbvictimes.indemme + x.nbvictimes.mort + x.nbvictimes.blessegrave + x.nbvictimes.blesseleger;
    printf("\n--- Bilan pour l'annee %d ---\n", x.annee);
    printf("Nombre d'accidents : %d\n", x.nbaccident);
    printf("Nombre total de victimes : %d\n", total);
    printf(" - Indemmes : %d\n", x.nbvictimes.indemme);
    printf(" - Tuées : %d\n", x.nbvictimes.mort);
    printf(" - Gravement blessées : %d\n", x.nbvictimes.blessegrave);
    printf(" - Légèrement blessées : %d\n", x.nbvictimes.blesseleger);
}

//Ici on veut consulter les accidents par années (entre 2005 et 2024)
void executer_mode_year_data(char *chemin_fichier) { 
    AnneeAccident tab[20];  // 20 = nombres d'années d'accidents entre 2005 et 2024 avec 2005 = 0 et 2024 = 19
    if (!charger_Donnees_annee(chemin_fichier, tab)) {
        return;
    }

    int annee = -1;
    while (annee != 0) {
        printf("\nEntrez une annee (2005 a 2024) ou 0 pour quitter : "); // On entre l'année à consulter

        if (scanf("%d", &annee) != 1) {
            scanf("%*s");
            annee = -1;
        }

        if (annee >= 2005 && annee <= 2024) {
            nombre_de_victimes(tab[annee - 2005]);
        } else if (annee != 0) {
            printf("Annee invalide.\n");
        }
    }
}

// Bonus 
// Pire année en terme de nombre d'accidents
void Pire_annee_accident(char *chemin_fichier) {
    AnneeAccident tab[20];

    // Charger les données en utilisant votre fonction existante
    if (!charger_Donnees_annee(chemin_fichier, tab)) {
        printf("Erreur lors du chargement des donnees pour trouver la pire annee.\n");
        return;
    }

    int pire_idx = 0;
    int max_accidents = tab[0].nbaccident; // le plus grand nombre d'accidents en une année

    // Parcourir toutes les années pour trouver celle avec le plus d'accidents
    for (int i = 1; i < 20; i++) {
        if (tab[i].nbaccident > max_accidents) {
            max_accidents = tab[i].nbaccident;
            pire_idx = i;
        }
    }

    printf("\n=== PIRE ANNEE EN TERMES DE NOMBRE D'ACCIDENTS ===\n");
    printf("L'annee la plus touchee est %d avec un total de %d accidents.\n", 
           tab[pire_idx].annee, tab[pire_idx].nbaccident); // On affiche la pire année en nombre d'accidents
    
    // Optionnel : afficher le détail des victimes pour cette année
    nombre_de_victimes(tab[pire_idx]);
}


// Meilleure année en termes de nombre d'accidents
void Meilleure_annee_accident(char *chemin_fichier) {
    AnneeAccident tab[20];

    // Charger les données en utilisant votre fonction existante
    if (!charger_Donnees_annee(chemin_fichier, tab)) {
        printf("Erreur lors du chargement des donnees pour trouver la meilleure annee.\n");
        return;
    }

    int meilleur_idx = 0;
    // On initialise avec une valeur très grande pour trouver le minimum
    int min_accidents = -1; 

    // Trouver la première année qui a des données (> 0) pour initialiser min_accidents
    for (int i = 0; i < 20; i++) {
        if (tab[i].nbaccident > 0) {
            min_accidents = tab[i].nbaccident;
            meilleur_idx = i;
            break;
        }
    }

    // Si aucune donnée n'a été trouvée
    if (min_accidents == -1) {
        printf("Aucune donnee d'accident trouvee.\n");
        return;
    }

    // Parcourir pour trouver le minimum
    for (int i = meilleur_idx + 1; i < 20; i++) {
        if (tab[i].nbaccident > 0 && tab[i].nbaccident < min_accidents) {
            min_accidents = tab[i].nbaccident; // le plus petit nombre d'accidents en une année
            meilleur_idx = i;
        }
    }

    printf("\nMEILLEURE ANNEE EN TERMES DE NOMBRE D'ACCIDENTS\n");
    printf("L'annee la moins touchee est %d avec un total de %d accidents.\n", 
           tab[meilleur_idx].annee, tab[meilleur_idx].nbaccident); // On affiche la meilleure année en nombre d'accidents

    // Optionnel : afficher le détail des victimes pour cette année
    nombre_de_victimes(tab[meilleur_idx]);
}


// Pire année en termes de nombre de morts
void Pire_annee_morts(char *chemin_fichier) {
    AnneeAccident tab[20];

    if (!charger_Donnees_annee(chemin_fichier, tab)) {
        printf("Erreur lors du chargement des donnees pour trouver la pire annee.\n");
        return;
    }

    int pire_idx = 0;
    int max_morts = tab[0].nbvictimes.mort; // le plus grand nombre de morts en une année

    // Parcourir toutes les années pour trouver celle avec le plus de morts
    for (int i = 1; i < 20; i++) {
        if (tab[i].nbvictimes.mort > max_morts) {
            max_morts = tab[i].nbvictimes.mort;
            pire_idx = i;
        }
    }

    printf("\nPIRE ANNEE EN TERMES DE NOMBRE DE MORTS\n");
    printf("L'annee la plus meurtriere est %d avec un total de %d personnes tuees.\n", 
           tab[pire_idx].annee, tab[pire_idx].nbvictimes.mort); // On affiche la pire année en nombre de morts
    
    nombre_de_victimes(tab[pire_idx]);
}

// Meilleure année en termes de nombre de morts
void Meilleure_annee_morts(char *chemin_fichier) {
    AnneeAccident tab[20];

    if (!charger_Donnees_annee(chemin_fichier, tab)) {
        printf("Erreur lors du chargement des donnees pour trouver la meilleure annee.\n");
        return;
    }

    int meilleur_idx = 0;
    int min_morts = -1;

    // Trouver la première année qui a des données (> 0 accidents) pour initialiser le minimum
    for (int i = 0; i < 20; i++) {
        if (tab[i].nbaccident > 0) {
            min_morts = tab[i].nbvictimes.mort; // le plus petit nombre de morts en une année
            meilleur_idx = i;
            break;
        }
    }

    if (min_morts == -1) {
        printf("Aucune donnee trouvee.\n");
        return;
    }

    // Parcourir pour trouver le minimum de morts parmi les années valides
    for (int i = meilleur_idx + 1; i < 20; i++) {
        if (tab[i].nbaccident > 0 && tab[i].nbvictimes.mort < min_morts) {
            min_morts = tab[i].nbvictimes.mort;
            meilleur_idx = i;
        }
    }

    printf("\nMEILLEURE ANNEE EN TERMES DE NOMBRE DE MORTS \n");
    printf("L'annee la moins meurtriere est %d avec un total de %d personnes tuees.\n", 
           tab[meilleur_idx].annee, tab[meilleur_idx].nbvictimes.mort); // On affiche la meilleure année en nombre de morts

    nombre_de_victimes(tab[meilleur_idx]);
}

// Pire année en termes de nombre de blessés (graves + légers)
void Pire_annee_blesses(char *chemin_fichier) {
    AnneeAccident tab[20];

    if (!charger_Donnees_annee(chemin_fichier, tab)) {
        printf("Erreur lors du chargement des donnees pour trouver la pire annee.\n");
        return;
    }

    int pire_idx = 0;
    int max_blesses = tab[0].nbvictimes.blessegrave + tab[0].nbvictimes.blesseleger; 

    // Parcourir toutes les années pour trouver celle avec le plus de blessés
    for (int i = 1; i < 20; i++) {
        int total_blesses = tab[i].nbvictimes.blessegrave + tab[i].nbvictimes.blesseleger;
        if (total_blesses > max_blesses) {
            max_blesses = total_blesses; // le plus grand nombre de blessés en une année
            pire_idx = i;
        }
    }

    printf("\n PIRE ANNEE EN TERMES DE NOMBRE DE BLESSES\n");
    printf("L'annee avec le plus de blesses est %d avec un total de %d personnes blessees (%d graves, %d legeres).\n", 
           tab[pire_idx].annee, 
           max_blesses,
           tab[pire_idx].nbvictimes.blessegrave,
           tab[pire_idx].nbvictimes.blesseleger); // On affiche la pire année en nombre de blessés

    
    nombre_de_victimes(tab[pire_idx]);
}

// Meilleure année en termes de nombre de blessés (graves + légers)
void Meilleure_annee_blesses(char *chemin_fichier) {
    AnneeAccident tab[20];

    if (!charger_Donnees_annee(chemin_fichier, tab)) {
        printf("Erreur lors du chargement des donnees pour trouver la meilleure annee.\n");
        return;
    }

    int meilleur_idx = 0;
    int min_blesses = -1;

    // Trouver la première année qui a des données (> 0 accidents) pour initialiser le minimum
    for (int i = 0; i < 20; i++) {
        if (tab[i].nbaccident > 0) {
            min_blesses = tab[i].nbvictimes.blessegrave + tab[i].nbvictimes.blesseleger;
            meilleur_idx = i;
            break;
        }
    }

    if (min_blesses == -1) {
        printf("Aucune donnee trouvee.\n");
        return;
    }

    // Parcourir pour trouver le minimum de blessés parmi les années valides
    for (int i = meilleur_idx + 1; i < 20; i++) {
        if (tab[i].nbaccident > 0) {
            int total_blesses = tab[i].nbvictimes.blessegrave + tab[i].nbvictimes.blesseleger;
            if (total_blesses < min_blesses) {
                min_blesses = total_blesses; // le plus petit nombre de blessés en une année
                meilleur_idx = i;
            }
        }
    }

    printf("\nMEILLEURE ANNEE EN TERMES DE NOMBRE DE BLESSES\n");
    printf("L'annee avec le moins de blesses est %d avec un total de %d personnes blessees (%d graves, %d legeres).\n", 
           tab[meilleur_idx].annee, 
           min_blesses,
           tab[meilleur_idx].nbvictimes.blessegrave,
           tab[meilleur_idx].nbvictimes.blesseleger); // On affiche la meilleure année en nombre de blessés

    nombre_de_victimes(tab[meilleur_idx]);
}

// Fonction qui regroupe tous les bonus de year_data
// Ici on veut afficher les extremums 
void executer_bonus_year_data(char *chemin_fichier) {
    
int choix = -1; //on initialise

    while (choix != 0) {
        printf("\n MENU BONUS YEAR_DATA\n\n");
        printf("1. Pire annee (nombre d'accidents)\n");
        printf("2. Meilleure annee (nombre d'accidents)\n");
        printf("3. Pire annee (nombre de morts)\n");
        printf("4. Meilleure annee (nombre de morts)\n");
        printf("5. Pire annee (nombre de blesses)\n");
        printf("6. Meilleure annee (nombre de blesses)\n");
        printf("7. Tout afficher d'un coup\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        
        if (scanf("%d", &choix) != 1) {
            scanf("%*s");
            choix = -1;
        }

        if (choix == 1) {
            Pire_annee_accident(chemin_fichier);
        } else if (choix == 2) {
            Meilleure_annee_accident(chemin_fichier);
        } else if (choix == 3) {
            Pire_annee_morts(chemin_fichier);
        } else if (choix == 4) {
            Meilleure_annee_morts(chemin_fichier);
        } else if (choix == 5) {
            Pire_annee_blesses(chemin_fichier);
        } else if (choix == 6) {
            Meilleure_annee_blesses(chemin_fichier);
        } else if (choix == 7) {
            Pire_annee_accident(chemin_fichier);
            Meilleure_annee_accident(chemin_fichier);
            Pire_annee_morts(chemin_fichier);
            Meilleure_annee_morts(chemin_fichier);
            Pire_annee_blesses(chemin_fichier);
            Meilleure_annee_blesses(chemin_fichier);
        } else if (choix != 0) {
            printf("Choix invalide, veuillez recommencer.\n");
        }
    }
}
