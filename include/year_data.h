#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

typedef struct{
    int indemme;
    int mort;
    int blessegrave;
    int blesseleger;
}Severite; // Ici on compte le nombre de victimes par type de sévérité


typedef struct tableaustatique{
  int annee;
  int tab[20]; // L'année est entre 2005 et 2024 avec tab[0]=2005
  int nbaccident; // On compte le nombre d'accidents
  Severite nbvictimes; // On compte le nombre total de victimes
}AnneeAccident;


//Ici on ajoute les prototypes de fonctions de year_data.c
int charger_Donnees_annee(const char *nom_fichier, AnneeAccident *donnees);
void nombre_de_victimes(AnneeAccident x);
void executer_mode_year_data(const char *chemin_fichier);

//Prototype bonus

// Fonction qui regroupe tous les bonus de year_data
void executer_bonus_year_data(const char *chemin_fichier);
