#define CRASH_DATA_H

#define AGE 255

typedef struct Victime {
    int type_usager;  // 1: conducteur, 2: passager, 3: piéton
    int genre;        // 1: masculin, 2: féminin, autre sinon
    int age;          // Âge au moment de l'accident (ou AGE)
    int gravite;      // 1: indemne, 2: tué, 3: blessé grave, 4: blessé léger
    struct Victime *suivant;
} Victime;

typedef struct Vehicule {
    char vehicule_id[8];       // identifiant vehicule
    int motif_trajet;          // raison trajet
    Victime *victimes;         // vers struct victime
    struct Vehicule *suivant;  // descend vers autre vehicules
} Vehicule;

typedef struct NoeudAccident {
    unsigned long long cle;    // cle accident
    Vehicule *vehicules;
    struct NoeudAccident *gauche;
    struct NoeudAccident *droite;
    int equilibre;
} NoeudAccident, *pNoeud;

// Fonctions de crash_data.c utilisées dans crash_execution-lecture.c 
pNoeud ajouter_donnee_accident(pNoeud racine, unsigned long long cle, char *vehicule_id, int motif_trajet, int type_usager, int genre, int age, int gravite);

pNoeud rechercher_accident(pNoeud n, unsigned long long cle);

void liberer_avl(pNoeud racine);

int decouper_colonnes(char *ligne, char *colonnes[], int max_colonnes);

unsigned long long construire_cle(char *annee_str, char *collision_id_str);

//point d'appel pour age data et year data (les deux l'appelle)
int texte_vers_int(char *str);

// Point d'entrée appelé par main.c 
void executer_mode_crash_data(char *chemin_fichier);

void executer_mode_place_du_mort(char *chemin_fichier);
