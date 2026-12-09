// Structure représentant un maillon de la liste chaînée (1 maillon = 1 âge)
typedef struct MaillonAge {
    int age;

    int nb_conducteurs;
    int nb_passagers;
    int nb_pietons;

    int nb_hommes_conducteurs;
    int nb_hommes_passagers;
    int nb_hommes_pietons;

    int nb_femmes_conductrices;
    int nb_femmes_passageres;
    int nb_femmes_pietonnes;

    int morts_conducteurs;
    int morts_passagers;
    int morts_pietons;

    struct MaillonAge *suivant;
} MaillonAge;

// Définition du type pointeur pAge
typedef MaillonAge *pAge;

// Fonction principale du mode AGE_DATA
void lancer_age_data(char *nom_fichier);
