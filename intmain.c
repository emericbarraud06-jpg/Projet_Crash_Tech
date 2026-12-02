#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "crash_data.h"
#include "year_data.h"
#include "age_data.h"


int main(int argc, char *argv[]) {  //argc c'est le npombre de mot ecrit et argv le nom du mode
    // 1. Vérifier qu'on a bien 2 arguments après ./crashTech 
    if (argc != 3) {
        printf("Erreur : il faut 2 arguments. Usage : %s <MODE> <fichier.csv>\n", argv[0]);
        return 1;
    }

    // 2. Vérifier que le fichier CSV existe et peut s'ouvrir 
    FILE *fichier = fopen(argv[2], "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", argv[2]);
        return 1;
    }
    fclose(fichier);

    // 3. Lancer le bon module selon le mode choisi 
    if (strcmp(argv[1], "CRASH_DATA") == 0) {
        executer_mode_crash_data(argv[2]);
    } else if (strcmp(argv[1], "YEAR_DATA") == 0) {
        executer_mode_year_data(argv[2]);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        executer_mode_age_data(argv[2]);
    } else {
        printf("Erreur : mode inconnu (choisir CRASH_DATA, YEAR_DATA ou AGE_DATA)\n");
        return 1;
    }

    return 0;
}













//int main(){
//FILE* fichier=NULL;
//AnneeAccident x = {0};


//fichier=fopen("crashtest.csv", "r");
//if(fichier==NULL){
    //printf("Ouverture du fichier impossible\n");
    //printf("code d'erreur = %d \n", errno );
    //printf("Message d'erreur = %s \n", strerror(errno) );
    //exit(1);
//}
  
//do{
    //printf("Quelle année souhaitez-vous consulter ?\n");
    //scanf("%d", &x.annee);
//} while(x.annee < 2005 || x.annee > 2024);

//if(charger_Donnees_annee("crashtest.csv", &x)){
    //nombre_de_victimes(x);
//}
      
//fclose(fichier);


  //return 0;
//}
