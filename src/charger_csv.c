pNoeud charger_avl_csv(const char *chemin_fichier) {
    FILE *fichier = fopen(chemin_fichier, "r");
    if (fichier == NULL) {
        perror("Erreur fatale lors de l'ouverture du fichier CSV");
        exit(EXIT_FAILURE);
    }

    char ligne[512];
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        fprintf(stderr, "Erreur fatale : le fichier CSV est vide ou illisible.\n");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }

    pNoeud racine = NULL;
    char *colonnes[9];
    size_t numero_ligne = 1;

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        numero_ligne++;
        if (ligne[0] == '\n' || ligne[0] == '\r' || ligne[0] == '\0') {
            continue;
        }

        if (decouper_colonnes(ligne, colonnes, 9) < 9) {
            fprintf(stderr, "Erreur fatale : format invalide à la ligne %zu.\n", numero_ligne);
            fclose(fichier);
            exit(EXIT_FAILURE);
        }

        unsigned long long cle = construire_cle(colonnes[0], colonnes[1]);
        int annee_accident = atoi(colonnes[0]);
        int annee_naissance = atoi(colonnes[7]);

        unsigned char age = AGE;
        if (colonnes[7][0] != '\0' && annee_naissance > 1880 && annee_naissance <= annee_accident) {
            int diff = annee_accident - annee_naissance;
            age = (diff < 255) ? (unsigned char)diff : AGE;
        }

        racine = ajouter_donnee_accident(
            racine,
            cle,
            colonnes[2],                        /* vehicule_id */
            (short)atoi(colonnes[8]),           /* purpose */
            (unsigned char)atoi(colonnes[4]),   /* user_type */
            (unsigned char)atoi(colonnes[6]),   /* gender */
            age,
            (unsigned char)atoi(colonnes[5])    /* severity */
        );
    }

    fclose(fichier);
    return racine;
}
