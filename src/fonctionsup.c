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
