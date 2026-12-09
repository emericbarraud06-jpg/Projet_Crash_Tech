pAge charger_donnees_age(char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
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

    int annee, emplacement, type_usager, gravite, genre, annee_naissance, trajet;
    char id_accident[32];
    char id_vehicule[32];

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        int nb_lus = sscanf(ligne, "%d;%31[^;];%31[^;];%d;%d;%d;%d;%d;%d",
                            &annee, id_accident, id_vehicule, &emplacement,
                            &type_usager, &gravite, &genre, &annee_naissance, &trajet);

        if (nb_lus != 9) {
            continue;
        }

        int age = annee - annee_naissance;
        if (age < 0 || age > 120 || annee_naissance < 1900) {
            continue;
        }

        // 1. On s'assure que le maillon pour cet âge existe
        tete = ajouter_age_si_absent(tete, age);

        // 2. On récupère ce maillon pour incrémenter ses compteurs
        pAge maillon = trouver_maillon(tete, age);

        if (type_usager == 1) maillon->nb_conducteurs++;
        else if (type_usager == 2) maillon->nb_passagers++;
        else if (type_usager == 3) maillon->nb_pietons++;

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
    int anneeLue, idAccident, emplacement, typeUsager, graviteLue;
    char vehicule[32];

    // Ignorer la ligne d'en-tête du fichier CSV
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        free(vus);
        fclose(fichier);
        return 0;
    }

    // Lecture ligne par ligne
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        // Colonnes : 1=annee, 2=id_accident, 3=vehicule, 4=emplacement, 5=usager, 6=gravite
        if (sscanf(ligne, "%d;%d;%31[^;];%d;%d;%d",
                   &anneeLue, &idAccident, vehicule, &emplacement, &typeUsager, &graviteLue) == 6) {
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
    }

    free(vus);
    fclose(fichier);
    return 1;
}
