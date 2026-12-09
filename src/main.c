#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "crash_data.h"
#include "year_data.h"
#include "age_data.h"


int main(int nbrmot, char *mode[]) {  //nbrmot c'est le nombre de mot ecrit par l'utilsateur et mode le nom du mode, c'es tune convention en C que ces infos soient extraites du terminal
    // 1. Vérifier qu'on a bien 2 arguments après ./crashTech 
    if (nbrmot != 3) {
        printf("Erreur : il faut 2 arguments. Usage : %s <MODE> <fichier.csv>\n", mode[0]);
        return 1;
    }

    // 2. Vérifier que le fichier CSV existe et peut s'ouvrir 
    FILE *fichier = fopen(mode[2], "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", mode[2]);
        return 1;
    }
    fclose(fichier);

    // 3. Lancer le bon module selon le mode choisi 
    if (strcmp(mode[1], "CRASH_DATA") == 0) {
        executer_mode_crash_data(mode[2]);
    } else if (strcmp(mode[1], "YEAR_DATA") == 0) {
        executer_mode_year_data(mode[2]);
    } else if (strcmp(mode[1], "AGE_DATA") == 0) {
        lancer_age_data(mode[2]);
    } else if (strcmp(mode[1], "PLACE_DU_MORT") == 0) {
        executer_mode_place_du_mort(mode[2]);
    } else if (strcmp(mode[1], "YEAR_BONUS") == 0) {
        executer_bonus_year_data(mode[2]);
    }
    else {
        printf("Erreur : mode inconnu (choisir CRASH_DATA, YEAR_DATA ou AGE_DATA)\n");
        return 1;
    }

    return 0;
}


