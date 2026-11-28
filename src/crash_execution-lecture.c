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

