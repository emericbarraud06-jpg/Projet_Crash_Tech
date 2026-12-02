#include "year_data.h"

// Fonction pour charger et analyser les données du fichier CSV
int charger_Donnees_annee(const char* nom_fichier, AnneeAccident* donnees) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Ouverture du fichier impossible\n");
        printf("code d'erreur = %d \n", errno);
        printf("Message d'erreur = %s \n", strerror(errno));
        return 0;
    }
  
    char ligne[1024];
    int anneeLue; 
    int graviteLue;

    // Ignorer la ligne d'en-tête du fichier CSV
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        fclose(fichier);
        return 0;
    }

    // Lecture ligne par ligne
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        // Adaptation selon le séparateur (ici un point-virgule ;)
        if (sscanf(ligne, "%d;%d", &anneeLue, &graviteLue) == 2) {
            if (anneeLue == donnees->annee) {
                donnees->nbaccident++; // On compte l'accident

                // Comptage selon la sévérité
                if (graviteLue == 1) {
                    donnees->nbvictimes.indemme++;
                } else if (graviteLue == 2) {
                    donnees->nbvictimes.mort++;
                } else if (graviteLue == 3) {
                    donnees->nbvictimes.blessegrave++;
                } else if (graviteLue == 4) {
                    donnees->nbvictimes.blesseleger++;
                }
            }
        }
    }
    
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

void executer_mode_year_data(const char *chemin_fichier) {
    AnneeAccident tab[20];
    if (!charger_Donnees_annee(chemin_fichier, tab)) {
        return;
    }

    int annee = -1;
    while (annee != 0) {
        printf("\nEntrez une annee (2005 a 2024) ou 0 pour quitter : ");
        scanf("%d", &annee);

        if (annee >= 2005 && annee <= 2024) {
            nombre_de_victimes(tab[annee - 2005]);
        } else if (annee != 0) {
            printf("Annee invalide.\n");
        }
    }
}
