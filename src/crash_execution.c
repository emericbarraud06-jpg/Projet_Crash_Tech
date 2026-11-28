void executer_mode_crash_data(const char *chemin_fichier) {
  
    printf("Chargement des données d'accidents dans l'AVL...\n");
    pNoeud racine = charger_avl_csv(chemin_fichier);
    printf("Chargement terminé.\n");

    char saisie_annee[32];
    char saisie_id[32];

    while (1) {
        printf("\nEntrez l'année de l'accident (ou 'q' pour quitter) : ");
        if (fgets(saisie_annee, sizeof(saisie_annee), stdin) == NULL) {
            break;
        }
        saisie_annee[strcspn(saisie_annee, "\r\n")] = '\0';

        if (strcmp(saisie_annee, "q") == 0 || strcmp(saisie_annee, "Q") == 0) {
            break;
        }

        printf("Entrez l'identifiant de l'accident (collision_id, ex: 00000001) : ");
        if (fgets(saisie_id, sizeof(saisie_id), stdin) == NULL) {
            break;
        }
        saisie_id[strcspn(saisie_id, "\r\n")] = '\0';

        unsigned long long cle_recherchee = construire_cle(saisie_annee, saisie_id);
        pNoeud resultat = rechercher_accident(racine, cle_recherchee);
        afficher_accident(resultat);
    }

    liberer_avl(racine);
}
