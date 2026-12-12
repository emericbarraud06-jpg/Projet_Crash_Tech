#include "age_data.h"
#include "crash_data.h" //pour les fonctions decouper colonne et texte vers int (Emeric)
#include <stdio.h>
#include <stdlib.h>

// Crée un maillon vide pour un âge donné
pAge creer_maillon(int age) {
    // Allocation dynamique d'un nouveau maillon en mémoire
    pAge nouveau = (pAge)malloc(sizeof(MaillonAge));
    if (nouveau == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
        exit(1);
    }
    
//Initialisation de l'âge et mise à zéro de tous les compteurs
    nouveau->age = age;
    nouveau->nb_conducteurs = 0;
    nouveau->nb_passagers = 0;
    nouveau->nb_pietons = 0;

    nouveau->nb_hommes_conducteurs = 0;
    nouveau->nb_hommes_passagers = 0;
    nouveau->nb_hommes_pietons = 0;

    nouveau->nb_femmes_conductrices = 0;
    nouveau->nb_femmes_passageres = 0;
    nouveau->nb_femmes_pietonnes = 0;

    nouveau->morts_conducteurs = 0;
    nouveau->morts_passagers = 0;
    nouveau->morts_pietons = 0;

    nouveau->suivant = NULL;
    return nouveau;
}

// Insère l'âge dans la liste triée s'il n'existe pas encore, et retourne la tête de la liste
pAge ajouter_age_si_absent(pAge tete, int age) {
    
    // Cas 1 : Liste vide ou insertion au tout début
    if (tete == NULL || age < tete->age) {
        pAge nouveau = creer_maillon(age);
        nouveau->suivant = tete;
        return nouveau;
        
    }

    // Cas 2 : L'âge est déjà en tête
    if (tete->age == age) {
        return tete;
    }

    // Cas 3 : Recherche de la bonne position dans la liste
    pAge courant = tete;
    while (courant->suivant != NULL && courant->suivant->age < age) {
        courant = courant->suivant;
    }

    // Si l'âge n'existe pas encore à cette position, on l'insère
    if (courant->suivant == NULL || courant->suivant->age != age) {
        pAge nouveau = creer_maillon(age);
        nouveau->suivant = courant->suivant;
        courant->suivant = nouveau;
    }

    return tete;
}

// Cherche et retourne l'adresse du maillon correspondant à un âge
pAge trouver_maillon(pAge tete, int age) {
    pAge courant = tete;
    while (courant != NULL) {
        if (courant->age == age) {
            return courant; // Maillon trouvé, on renvoie son adresse
        }
        courant = courant->suivant;
    }
    return NULL; // L'âge n'est pas présent dans la liste
}

// Lit le fichier CSV et construit la liste chaînée
pAge charger_donnees_age(char *nom_fichier) {
    
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier); //Pas de fichier
        exit(1);
    }

    pAge tete = NULL;
    char ligne[256];

   // Ignorer la ligne d'en-tête
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        printf("Erreur : le fichier est vide.\n");
        fclose(fichier);
        exit(1);
    }

    char *colonnes[9]; // Tableau de pointeurs vers les 9 colonnes d'une ligne CSV

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        // Ignorer les lignes vides éventuelles
        if (ligne[0] == '\n' || ligne[0] == '\r' || ligne[0] == '\0') {
            continue;
        }

        if (decouper_colonnes(ligne, colonnes, 9) < 8) { //Fonction du crash_data pour découper les colonnes aux ';' et recup les infos des colonnes dans colonnes[] 
            continue;  // Si moins des 8 colonnees necessaires on arrete de lire cette ligne et on passe à celle d'apres car corrompue
        }

        // Si l'année ou l'année de naissance est vide, impossible de calculer l'âge
        if (colonnes[0][0] == '\0' || colonnes[7][0] == '\0') { // colonnes[colonne][premier caractere de cette colonne], donc si vide alors on peut pas avoir l'age
            continue;
        }

        //fonction aussi dans le crash data pour passer les infos en char de colonnes en int 
        int annee = texte_vers_int(colonnes[0]); 
        int type_usager = texte_vers_int(colonnes[4]);
        int gravite = texte_vers_int(colonnes[5]);
        int genre = texte_vers_int(colonnes[6]);
        int annee_naissance = texte_vers_int(colonnes[7]);

        // Calcul de l'âge et filtrage des valeurs aberrantes
        int age = annee - annee_naissance;
        if (age < 0 || age > 120 || annee_naissance < 1900) {
            continue;
        }

        // 1. On s'assure que le maillon pour cet âge existe
        tete = ajouter_age_si_absent(tete, age);

        // 2. On récupère ce maillon pour incrémenter ses compteurs
        pAge maillon = trouver_maillon(tete, age);

        // Comptage croisé par genre (1: Homme, 2: Femme) et type d'usager
        if (type_usager == 1) maillon->nb_conducteurs++;
        else if (type_usager == 2) maillon->nb_passagers++;
        else if (type_usager == 3) maillon->nb_pietons++;
        
        //  Comptage croisé par genre (1: Homme, 2: Femme) et type d'usager
        if (genre == 1) {
            if (type_usager == 1) maillon->nb_hommes_conducteurs++;
            else if (type_usager == 2) maillon->nb_hommes_passagers++;
            else if (type_usager == 3) maillon->nb_hommes_pietons++;
        } else if (genre == 2) {
            if (type_usager == 1) maillon->nb_femmes_conductrices++;
            else if (type_usager == 2) maillon->nb_femmes_passageres++;
            else if (type_usager == 3) maillon->nb_femmes_pietonnes++;
        }

        // 3. Comptage des personnes décédées (gravite == 2)
        if (gravite == 2) {
            if (type_usager == 1) maillon->morts_conducteurs++;
            else if (type_usager == 2) maillon->morts_passagers++;
            else if (type_usager == 3) maillon->morts_pietons++;
        }
    }

    fclose(fichier);
    return tete;
}
// Récupère le nombre de personnes d'un maillon selon les filtres choisis
//  filtre_genre : 0 = tous, 1 = hommes, 2 = femmes
//  filtre_usager : 0 = tous, 1 = conducteurs, 2 = passagers, 3 = piétons
int obtenir_compte_filtre(pAge m, int filtre_genre, int filtre_usager) {
    if (filtre_genre == 0) {
        if (filtre_usager == 0) return m->nb_conducteurs + m->nb_passagers + m->nb_pietons;
        if (filtre_usager == 1) return m->nb_conducteurs;
        if (filtre_usager == 2) return m->nb_passagers;
        if (filtre_usager == 3) return m->nb_pietons;
    } else if (filtre_genre == 1) {
        if (filtre_usager == 0) return m->nb_hommes_conducteurs + m->nb_hommes_passagers + m->nb_hommes_pietons;
        if (filtre_usager == 1) return m->nb_hommes_conducteurs;
        if (filtre_usager == 2) return m->nb_hommes_passagers;
        if (filtre_usager == 3) return m->nb_hommes_pietons;
    } else if (filtre_genre == 2) {
        if (filtre_usager == 0) return m->nb_femmes_conductrices + m->nb_femmes_passageres + m->nb_femmes_pietonnes;
        if (filtre_usager == 1) return m->nb_femmes_conductrices;
        if (filtre_usager == 2) return m->nb_femmes_passageres;
        if (filtre_usager == 3) return m->nb_femmes_pietonnes;
    }
    return 0;
}

// Affiche la pyramide des âges en pourcentages
void afficher_pyramide(pAge tete, int filtre_genre, int filtre_usager) {
    // 1er parcours : calcul du nombre total de victimes correspondant aux filtres
    int total_personnes = 0;
    pAge courant = tete;

    while (courant != NULL) {
        total_personnes = total_personnes + obtenir_compte_filtre(courant, filtre_genre, filtre_usager);
        courant = courant->suivant;
    }

    if (total_personnes == 0) {
        printf("\nAucune personne trouvee pour ces criteres.\n");
        return;
    }

    printf("\n- PYRAMIDE DES AGES (Total : %d personnes) -\n", total_personnes);
    printf("Age | Pourcentage | Graphique\n");
    printf("----+-------------+----------------------------------------\n");

    // 2e parcours : affichage ligne par ligne du pourcentage et de la barre
    courant = tete;
    while (courant != NULL) {
        int nb = obtenir_compte_filtre(courant, filtre_genre, filtre_usager);

        if (nb > 0) {
            float pourcentage = ((float)nb / (float)total_personnes) * 100.0;
            printf("%3d |   %5.2f %%   | ", courant->age, pourcentage);

            int nb_diese = (int)(pourcentage * 5);
            for (int i = 0; i < nb_diese; i++) {
                printf("#");
            }
            printf(" (%d)\n", nb);
        }
        courant = courant->suivant;
    }
}


// BONUS : Affiche la pyramide des âges regroupée par tranches d'âge
void afficher_par_tranches(pAge tete, int filtre_genre, int filtre_usager) {
    //  Calcul du total global pour le calcul des pourcentages
     int total_personnes = 0;
     pAge courant = tete;
     while (courant != NULL) {
        total_personnes = total_personnes + obtenir_compte_filtre(courant, filtre_genre, filtre_usager);
        courant = courant->suivant;
   }
     if (total_personnes == 0) {
         printf("\nAucune personne trouvee pour ces criteres.\n");
         return;
    }

    // Tableau des effectifs cumulés pour chacune des 5 tranches d'âge
     int tranches[5] = {0, 0, 0, 0, 0};
     char *noms_tranches[5] = {
         "0 - 17 ans (Mineurs)      ",
         "18 - 24 ans (Jeunes)      ",
         "25 - 44 ans (Adultes)     ",
         "45 - 64 ans (Seniors)     ",
         "65 ans et + (Aines)       "
    };
// Répartition des effectifs de chaque maillon dans sa tranche correspondante
courant = tete;
     while (courant != NULL) {
         int nb = obtenir_compte_filtre(courant, filtre_genre, filtre_usager);

         if (courant->age <= 17) {
             tranches[0] += nb;
         } else if (courant->age <= 24) {
            tranches[1] += nb;
         } else if (courant->age <= 44) {
             tranches[2] += nb;
         } else if (courant->age <= 64) {
             tranches[3] += nb;
         } else {
             tranches[4] += nb;
         }
         courant = courant->suivant;
     }

printf("\n--- REPARTITION PAR TRANCHES D'AGE (Total : %d personnes) ---\n", total_personnes);
     printf("Tranche d'age              | Pourcentage | Graphique\n");
     printf("---------------------------+-------------+----------------------------------\n");

     for (int i = 0; i < 5; i++) {
         float pourcentage = ((float)tranches[i] / (float)total_personnes) * 100.0;
         printf("%s |   %5.2f %%   | ", noms_tranches[i], pourcentage);

         //BONUS : Affiche le pourcentage de décès (conducteurs/passagers vs piétons) pour un âge donné
         int nb_diese = (int)(pourcentage / 2);
         for (int j = 0; j < nb_diese; j++) {
             printf("#");
         }
         printf(" (%d)\n", tranches[i]);
     }
 }

// Libère toute la mémoire allouée
void liberer_liste(pAge tete) {
    pAge courant = tete;
    pAge a_supprimer = NULL;

    while (courant != NULL) {
        a_supprimer = courant;
        courant = courant->suivant;
        free(a_supprimer);
    }
}

//BONUS : Affiche le pourcentage de décès (conducteurs/passagers vs piétons) pour un âge donné
void afficher_morts_par_age(pAge tete, int age_recherche) {
    pAge m = trouver_maillon(tete, age_recherche);

    if (m == NULL) {
        printf("\nAucune donnee trouvee pour l'age %d ans.\n", age_recherche);
        return;
    }
    //  Regroupement des personnes décédées à bord d'un véhicule (conducteurs + passagers)
    int morts_cond_pass = m->morts_conducteurs + m->morts_passagers;
    int total_morts = morts_cond_pass + m->morts_pietons;

    if (total_morts == 0) {
        printf("\nAucun deces enregistre a l'age de %d ans.\n", age_recherche);
        return;
    }
    // Calcul des proportions en pourcentage
    float pct_cond_pass = ((float)morts_cond_pass / (float)total_morts) * 100.0f;
    float pct_pietons = ((float)m->morts_pietons / (float)total_morts) * 100.0f;

    printf("\n REPARTITION DES DECES A %d ANS (Total : %d morts) \n", age_recherche, total_morts);
    printf("Conducteurs / Passagers : %.2f %% (%d morts : %d cond., %d pass.)\n",
           pct_cond_pass, morts_cond_pass, m->morts_conducteurs, m->morts_passagers);
    printf("Pietons                 : %.2f %% (%d morts)\n",
           pct_pietons, m->morts_pietons);
}

// Menu principal du mode AGE_DATA
void lancer_age_data(char *nom_fichier) {
    printf("Chargement des donnees en cours...\n");
    pAge tete = charger_donnees_age(nom_fichier);
    printf("Chargement termine !\n");

    int choix = -1;
    while (choix != 0) {
        printf("\n ----- MENU AGE_DATA -----\n");
        printf("1. Afficher la pyramide globale (tout le monde)\n");
        printf("2. Filtrer par type d'usager (Conducteur / Passager / Pieton)\n");
        printf("3. Filtrer par genre (Homme / Femme)\n");
        printf("4. Filtrer par genre ET type d'usager (ex: femmes pietonnes)\n");
        printf("5. Pourcentage de morts par age (Conducteur/Passager vs Pieton)\n");
        printf("0. Quitter le programme\n");
        printf("Votre choix : ");
        // Vérification de la saisie utilisateur et vidage du buffer en cas d'erreur
        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n');
            choix = -1;
            continue;
        }

        int filtre_genre = 0;
        int filtre_usager = 0;
        if (choix == 2 || choix == 4) {
            do {
                printf("Quel type d'usager ? (1: Conducteur, 2: Passager, 3: Pieton) : ");
                if (scanf("%d", &filtre_usager) != 1) {
                    scanf("%*s");//  Ignore le mot invalide saisi pour éviter une boucle infinie
                    filtre_usager = -1;
                }
            } while (filtre_usager != 1 && filtre_usager != 2 && filtre_usager != 3);
        }

        if (choix == 3 || choix == 4) {
            do {
                printf("Quel genre ? (1: Homme, 2: Femme) : ");
                if (scanf("%d", &filtre_genre) != 1) {
                    scanf("%*s"); // Ignore le mot invalide saisi
                    filtre_genre = -1;
                }
            } while (filtre_genre != 1 && filtre_genre != 2);
        }

        if (choix >= 1 && choix <= 4) {
            int mode_affichage = -1;
            do {
                printf("Quel mode d'affichage ? (1: Age par age, 2: Par tranches d'age) : ");
                if (scanf("%d", &mode_affichage) != 1) {
                    scanf("%*s"); // Ignore le mot invalide saisi
                    mode_affichage = -1;
                }
            } while (mode_affichage != 1 && mode_affichage != 2);

            if (mode_affichage == 2) {
                afficher_par_tranches(tete, filtre_genre, filtre_usager);
            } else if (mode_affichage == 1) {
                afficher_pyramide(tete, filtre_genre, filtre_usager);
            }
        } else if (choix == 5) {
            int age_saisi = -1;
            printf("Entrez un age (entre 0 et 120) : ");
            if (scanf("%d", &age_saisi) == 1 && age_saisi >= 0 && age_saisi <= 120) {
                afficher_morts_par_age(tete, age_saisi);
            } else {
                while (getchar() != '\n');
                printf("Age invalide.\n");
            }
        } else if (choix != 0) {
            printf("Choix invalide, veuillez recommencer.\n");
        }
    }
    
    // Libération complète de la liste chaînée avant de quitter 
    liberer_liste(tete);
    printf("Memoire liberee.\n");
}
