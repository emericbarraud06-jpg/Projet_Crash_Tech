#include "crash_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//(A savoir : on fait du %s en lecture et pas du %d car certaine colonnes des fichiers peuvent etre vides et le %d ne peut pas les lire contrairement au %s)

//TRADUCTION DES CODES NUMÉRIQUES DU CSV EN TEXTE LISIBLE

const char *libelle_motif_trajet(int motif) {  //Fonction lecture du motif du trajet (colonne 8) on utilise const parce que les données vont pas changées (constante)
    switch (motif) {  // Compare ce qui est lue avec 1-2-3-4-5 et renvoie l'action correspondante
        case 1:  return "Domicile - travail";
        case 2:  return "Domicile - école";
        case 3:  return "Courses";
        case 4:  return "Déplacement professionnel";
        case 5:  return "Loisirs";
        default:
            if (motif >= 6) {       // Pour le motif 9 (autres)
                return "Autres";
            }
            return "Non renseigné";  // Si case vide
    }
}

const char *libelle_type_usager(int type) { //Fonction lecture du type d'usager 5eme colonne ou colonnes[4]
    switch (type) {
        case 1:  return "Conducteur";
        case 2:  return "Passager";
        case 3:  return "Piéton";
        default: return "Inconnu";
    }
}

const char *libelle_genre(int genre) { //Fonction lecture du genre (1=homme et 2=femme) colonne 7
    switch (genre) {
        case 1:  return "Masculin";
        case 2:  return "Féminin";
        default: return "Non relevé";
    }
}

const char *libelle_gravite(int gravite) { //Fonction lecture de la gravité des blessures colonne 6
    switch (gravite) {
        case 1:  return "Indemne";
        case 2:  return "Tué";
        case 3:  return "Blessé grave";
        case 4:  return "Blessé léger";
        default: return "Inconnue";
    }
}


// AFFICHAGE D'UN ACCIDENT ET LECTURE DU FICHIER CSV

void afficher_accident(pNoeud accident) { 
    if (accident == NULL) {   //Si aucun accident trouvé
        printf("Aucun accident ne correspond à cette recherche.\n");
        return;
    }

    printf("\nRécapitulatif de l'accident (Clé : %llu)\n", accident->cle);

    // Parcours de tous les véhicules et victime de l'accident avec double boucle while 
    Vehicule *veh = accident->vehicules;
    while (veh != NULL) {                                         //boucle externe parcourt la liste de vehicule de l'accident
        printf("\nVéhicule [%s] | Motif de trajet : %s\n", veh->vehicule_id, libelle_motif_trajet(veh->motif_trajet));

        // Parcours de toutes les victimes de ce véhicule 
        Victime *vic = veh->victimes;
        int num_victime = 1;
        
        while (vic != NULL) {                                     //boucle interne parcourt les victimes de ce vehicule
            printf("  - Victime %d (%s) : ", num_victime++, libelle_type_usager(vic->type_usager));
            if (vic->age == AGE) {  // AGE defini dans le .h commme égale à 255 (si il n'y a pas d'age)
                printf("Âge inconnu");
            } 
            else {
                printf("%d ans", vic->age);
            }
            printf(" | Genre : %s | Gravité : %s\n", libelle_genre(vic->genre), libelle_gravite(vic->gravite));
            vic = vic->suivant;
        }
        veh = veh->suivant;
    }
    printf("--------------------------------\n");
}

int texte_vers_int(char *str) { // pour passer de caractere a chiffre (gère aussi le - )
    int resultat = 0;
    int signe = 1; //mémorise si le nombre est positive ou négative
    int i = 0;

    //détéction du signe
    if (str[i] == '-') { 
        signe = -1;  //Sera utilisé pour le return ( on renvoie le resultat *-1 pour avoir quelque chose de négatif)
        i++;
    } else if (str[i] == '+') {
        i++;
    }

    //lecture et construction du nombre 
    while (str[i] >= '0' && str[i] <= '9') { // On avance caractere par caractere
        resultat = resultat * 10 + (str[i] - '0'); //on utilise la charte ascii
        i++;
    }

    return signe * resultat;
}

pNoeud charger_avl_csv( char *chemin_fichier) {  //Lecture du fichier CSV et constructuion de l'AVL
    
    FILE *fichier = fopen(chemin_fichier, "r");   // Ouverture du fichier en lecture
    
    if (fichier == NULL) {
        printf("Erreur d'ouverture du fichier CSV");
        exit(EXIT_FAILURE);
    }

    char ligne[512];   // Tampon de la ligne pour stocker temporairement les infos (512 choisi car large)
    // Lecture et vérification de la première ligne (en-tête)
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        fprintf(stderr, "Erreur : le fichier CSV est vide.\n");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }

    pNoeud racine = NULL;
    char *colonnes[9];
    int numero_ligne = 1;

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) { // tant que les lignes lues ne sont pas null ça continue
        numero_ligne++;

        // Ignore les éventuelles lignes vides
        if (ligne[0] == '\n' || ligne[0] == '\r' || ligne[0] == '\0') {
            continue;   // coninue c'est comme break mais on sort pas du while, juste on passe à l'iteration suivante 
        }

        // Découpe la ligne en 9 morceaux grâce aux points-virgules
        if (decouper_colonnes(ligne, colonnes, 9) < 9) {   // Si il n'y a pas suffisament de colonnes, on arrete et on passe a la ligne d'apres
            fprintf(stderr, "Erreur : format invalide à la ligne %d.\n", numero_ligne); // stderr = sortie d'erreur sur le terminal
            liberer_avl(racine);
            fclose(fichier);
            exit(EXIT_FAILURE);
        }

        // Construction de la clé unique (ex: 2005 + 00000004 -> 200500000004)
        unsigned long long cle = construire_cle(colonnes[0], colonnes[1]);

        // Calcul de l'âge au moment de l'accident
        int annee_accident = texte_vers_int(colonnes[0]);
        int annee_naissance = texte_vers_int(colonnes[7]);
        int age = AGE;  // Pour l'instant age =255 et ne sera remplacé que si date coherente

        if (colonnes[7][0] != '\0' && annee_naissance > 1880 && annee_naissance <= annee_accident) {  // Verification de la plausibilité des infos 
            int diff = annee_accident - annee_naissance;
            if (diff < AGE) {
                age = diff; // Age mis à jour
            }
        }

        // Insertion de l'accident, du véhicule et de la victime de la ligne dans l'AVL
        racine = ajouter_donnee_accident(racine, cle, colonnes[2],                  // vehicle_id
                                                      texte_vers_int(colonnes[8]),  // raison
                                                      texte_vers_int(colonnes[4]),  // utilisateur
                                                      texte_vers_int(colonnes[6]),  // genre
                                                      age,
                                                      texte_vers_int(colonnes[5])   // severité
                                         );
    }

    fclose(fichier);
    return racine;
}


// MENU INTERACTIF DU MODE CRASH_DATA

void executer_mode_crash_data( char *chemin_fichier) {
    printf("Chargement des données d'accidents dans l'AVL...\n");
    pNoeud racine = charger_avl_csv(chemin_fichier);  // Pour lire et charger tout le CSV
    printf("Chargement terminé.\n");

    char saisie_annee[32];  // On prend large pour etre sur de ne pas dépasser (tampon)
    char saisie_id[32];

    while (1) {     //Fait le programme en continue car 1 est toujours vrai
        printf("\nEntrez l'annee de l'accident (entre 2005 et 2024) ou 0 pour quitter : ");
        scanf("%31s", saisie_annee);

        // Si l'utilisateur tape 0, on quitte la boucle 
        if (strcmp(saisie_annee, "0") == 0) {
            break;
        }

        // On convertit en int et on vérifie que c'est bien entre 2005 et 2024 
        int annee = texte_vers_int(saisie_annee);
        while (annee < 2005 || annee > 2024) {
            printf("Annee invalide ! Veuillez entrer une annee entre 2005 et 2024 (ou 0 pour quitter) : ");
            scanf("%31s", saisie_annee);

            if (strcmp(saisie_annee, "0") == 0) {
                break; // Permet de quitter
            }
            annee = texte_vers_int(saisie_annee); // On redemande à la saisir
        }

        // Si l'utilisateur a tapé 0 dans le petit while, on sort aussi du grand while
        if (strcmp(saisie_annee, "0") == 0) {
            break;
        }
          
        // L'année est bonne : on lit l'identifiant et on lance la recherche 
        printf("Entrez l'identifiant de l'accident (collision_id, ex: 00000001) : ");
        scanf("%31s", saisie_id);

        unsigned long long cle_recherchee = construire_cle(saisie_annee, saisie_id);
        pNoeud resultat = rechercher_accident(racine, cle_recherchee);
        afficher_accident(resultat);
    }
    // Libère toute la mémoire de l'arbre et des listes chaînées avant de quitter 
    liberer_avl(racine);
}

// BONUS PLACE_DU_MORT

void executer_mode_place_du_mort(char *chemin_fichier) { // On place la fonction dans le crash_data pour pouvoir directement utilisé certaines fonctions déja presentes
    
    FILE *fichier = fopen(chemin_fichier, "r"); // On ouvre en lecture seule
    if (fichier == NULL) {
        printf("Erreur d'ouverture du fichier CSV");
        return;
    }

    char ligne[512]; // Pour accueillir tout les caracteres d'une ligne (en moyenne 30) donc on est large (se fait reset a chaque changement de ligne)
    
    // Ignorer la ligne d'en-tête et vérifie que la premiere ligne ne soit pas vide ( et donc le tableau vide)
    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        fclose(fichier);
        return;
    }
    //On initialise les nouvelles variables
    unsigned long total_decedes = 0;
    unsigned long decedes_place_avant = 0;
    char *colonnes[9];

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {            //va lire le reste du fichier CSV ligne par ligne jusqu'à la fin (NULL) afin de compter tous les décès et d'isoler ceux survenus à la place passager avant
        if (ligne[0] == '\n' || ligne[0] == '\r' || ligne[0] == '\0') {
            continue;                                                       //l'instruction 'continue' interrompt immédiatement le tour de boucle en cours et passe directement à l'itération suivante si ligne nulle
        }
        if (decouper_colonnes(ligne, colonnes, 9) < 6) {   //decoupe les lignes et verifie qu'on a bien les 5 premieres colonnes
            continue;
        }

        int place = texte_vers_int(colonnes[3]);        // location : 2 désigne la place passager avant
        int type_usager = texte_vers_int(colonnes[4]);  // user_type : 2 confirme qu'il s'agit bien d'un passager
        int gravite = texte_vers_int(colonnes[5]);      // severity : 2 correspond à une victime décédée (« Tué »)

        if (gravite == 2) {
            total_decedes++;  //Pour savoir combien de personnes décédées de maniere generale (et faire le pourcentage)
            if (place == 2 && type_usager == 2) { // si les 2 conds sont validé le count augmente
                decedes_place_avant++;
            }
        }
    }

    fclose(fichier);

    printf("\nRésultat du mode PLACE_DU_MORT   \n\n");
    if (total_decedes == 0) {
        printf("Aucune personne décédée trouvée dans ce fichier.\n");
    } 
    else {
        float pourcentage = ((float)decedes_place_avant / (float)total_decedes) * 100.0; //calcul du pourcentage de mort
        
        printf("Nombre total de personnes décédées     : %lu \n", total_decedes);
        printf("Décédées à la place passager avant     : %lu \n", decedes_place_avant);
        printf("Pourcentage à la place du mort         : %.2f %%\n", pourcentage);   // c'est comme cela qu'on écrit un pourcentage
    }
    printf("\n\n");
}
