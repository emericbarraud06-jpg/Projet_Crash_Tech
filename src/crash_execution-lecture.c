void afficher_accident(pNoeud accident) {

    if (accident == NULL) {
        printf("Aucun accident ne correspond à cette recherche.\n");
        return;
    }

    printf("\n=== Récapitulatif de l'accident (Clé : %llu) ===\n", accident->cle);

    const Vehicule *veh = accident->vehicules;
    while (veh != NULL) {
        printf("\nVéhicule [%s] | Motif de trajet : %s\n",veh->vehicule_id, libelle_motif_trajet(veh->motif_trajet));

        const Victime *vic = veh->victimes;
        int num_victime = 1;
        while (vic != NULL) {
        
            printf("  - Victime %d (%s) : ", num_victime++, libelle_type_usager(vic->type_usager));
            if (vic->age == AGE) {
            
                printf("Âge inconnu");
            } else {
            
                printf("%d ans", vic->age);
            }
            printf(" | Genre : %s | Gravité : %s\n", libelle_genre(vic->genre), libelle_gravite(vic->gravite));
            vic = vic->suivant;
        }
        veh = veh->suivant;
    }
    printf("====================================================\n");
}

int texte_vers_int(const char *str) { //pour passer de caractere a chiffre
    int resultat = 0;
    int signe = 1;
    int i = 0;

    if (str[i] == '-') {
        signe = -1;
        i++;
    } else if (str[i] == '+') {
        i++;
    }

    while (str[i] >= '0' && str[i] <= '9') {
        resultat = resultat * 10 + (str[i] - '0');
        i++;
    }

    return signe * resultat;
}

pNoeud charger_avl_csv(const char *chemin_fichier) {
    
    FILE *fichier = fopen(chemin_fichier, "r");
    
    if (fichier == NULL) {
        exit(EXIT_FAILURE);
    }

    char ligne[512];
    // Lecture et vérification de la première ligne (l'en-tête des colonnes) 
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        fprintf(stderr, "Erreur : le fichier CSV est vide.\n");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }

    pNoeud racine = NULL;
    char *colonnes[9];
    int numero_ligne = 1;

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) { //tant qu'il y a des lignes ca continue
        numero_ligne++;

        // Ignore les éventuelles lignes vides 
        if (ligne[0] == '\n' || ligne[0] == '\r' || ligne[0] == '\0') {
            continue;
        }

        // Découpe la ligne en 9 morceaux grâce aux points-virgules 
        if (decouper_colonnes(ligne, colonnes, 9) < 9) {
            fprintf(stderr, "Erreur : format invalide à la ligne %d.\n", numero_ligne);
            fclose(fichier);
            exit(EXIT_FAILURE);
        }

        // Construction de la clé unique (ex: 2005 + 00000004 -> 200500000004) 
        unsigned long long cle = construire_cle(colonnes[0], colonnes[1]);

        // Calcul de l'âge au moment de l'accident 
        int annee_accident = texte_vers_int(colonnes[0]);
        int annee_naissance = texte_vers_int(colonnes[7]);
        int age = AGE;

        if (colonnes[7][0] != '\0' && annee_naissance > 1880 && annee_naissance <= annee_accident) {
            int diff = annee_accident - annee_naissance;
            if (diff < AGE) {
                age = diff;
            }
        }

        // Insertion de l'accident, du véhicule et de la victime dans l'AVL 
        racine = ajouter_donnee_accident(racine, cle, colonnes[2],                  // vehicle_id 
                                                      texte_vers_int(colonnes[8]),  // raison 
                                                      texte_vers_int(colonnes[4]),  // utilisateur
                                                      texte_vers_int(colonnes[6]),  // gendre 
                                                      age,
                                                      texte_vers_int(colonnes[5])   // severité
                                         );
    }

    fclose(fichier);
    return racine;
}
