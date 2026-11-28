#include "crash_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

pNoeud rotationgauche(pNoeud n){

  if(n==NULL || n->fd==NULL){
    return n;
  }
  pNoeud pivot = n->fd;
  int anc_a = n->equilibre;
  int anc_p = pivot->equilibre;
  
  n->fd = pivot->fg;
  pivot->fg = n;
  
  n->equilibre = anc_a - 1;
  if(anc_p > 0){
    n->equilibre = n->equilibre - an_p;
  }
  pivot->equilibre = anc_p - 1;
  if(n->equilibre < 0){
    pivot->equilibre = pivot->equilibre + n->equilibre;
  }
  return pivot;
}

pNoeud rotationdroite(pNoeud n){

  if(n==NULL || n->fg==NULL){
    return n;
  }
  pNoeud pivot = n->fg;
  int anc_a = n->equilibre;
  int anc_p = pivot->equilibre;
  
  n->fg = pivot->fd;
  pivot->fd = n;
  
  n->equilibre = anc_a + 1;
  if(anc_p < 0){
    n->equilibre = n->equilibre - an_p;
  }
  pivot->equilibre = anc_p + 1;
  if(n->equilibre > 0){
    pivot->equilibre = pivot->equilibre + n->equilibre;
  }
  return pivot;
}

pNoeud doublerotationgauche(pNoeud n){
  
  if(n!= NULL && n->fd!= NULL){
  
    n->fd = rotationdroite(n->fd);
    n = rotationgauche(n);
  }
  return n;
}

pNoeud doublerotationdroite(pNoeud n){
  
  if(n!= NULL && n->fg!= NULL){
  
    n->fg = rotationgauche(n->fg);
    n = rotationdroite(n);
  }
  return n;
}

pNoeud equilibreAVL(pNoeud n){

  if(n==NULL){
    return NULL;
  }
  if(n->equilibre >= 2){
    
    if(n->fd != NULL && n->fg->equilibre >=0){
      
      return rotationgauche(n);
    }
    else{
      
      return doublerotationgauche(n);
    }
  }
  else if(n->equilibre <=-2){
    
    if(n->fg != NULL && n->fg->equilibre <= 0){
      
      return rotationdroite(n);
    }
    else{
      
      return doublerotationdroite(n);
    }
  }
  return n;
}

sVictime *creer_victime(int type_usager,int genre, int age,int gravite) {
    Victime *v = malloc(sizeof(Victime));
    if (v == NULL) {
        exit(1);
    }
    v->type_usager = type_usager;
    v->genre = genre;
    v->age = age;
    v->gravite = gravite;
    v->suivant = NULL;
    return v;
}

pNoeud creer_noeud_accident(unsigned long long cle) {
    pNoeud noeud = malloc(sizeof(NoeudAccident));
    if (noeud == NULL) {
        exit(1);
    }
    noeud->cle = cle;
    noeud->vehicules = NULL;
    noeud->fg = NULL;
    noeud->fd = NULL;
    noeud->equilibre = 0;
    return noeud;
}

pNoeud inserer_ou_recuperer_noeud(pNoeud n,unsigned long long cle, int *h,pNoeud *noeud_cible) {

    if (n == NULL) {
        *noeud_cible = creer_noeud_accident(cle);
        *h = 1;
        return *noeud_cible;
    }

    if (cle < n->cle) {
        n->fg = inserer_ou_recuperer_noeud(n->fg, cle, h, noeud_cible);
        if (*h != 0) {
            n->equilibre += 1;
            if (n->equilibre == 0) {
                *h = 0;
            } else if (n->equilibre == 2) {
                racine = equilibrer_avl(n);
                *h = 0;
            }
        }
    } else if (cle > n->cle) {
        n->fd = inserer_ou_recuperer_noeud(n->fd, cle, h, noeud_cible);
        if (*h != 0) {
            n->equilibre -= 1;
            if (n->equilibre == 0) {
                *h = 0;
            } else if (n->equilibre == -2) {
                n = equilibrer_avl(n);
                *h = 0;
            }
        }
    } else {
        *noeud_cible = n;
        *h = 0;
    }

    return n;
}


pNoeud ajouter_donnee_accident(pNoeud racine, unsigned long long cle, int *vehicule_id, int motif_trajet, int type_usager, int genre, int age, int gravite) {
    pNoeud accident = NULL;
    int h = 0;
    racine = inserer_ou_recuperer_noeud(racine, cle, &h, &accident);

    // Recherche du véhicule dans la liste chaînée de l'accident
    Vehicule *veh_courant = accident->vehicules;
    while (veh_courant != NULL && strcmp(veh_courant->vehicule_id, vehicule_id) != 0) {
        veh_courant = veh_courant->suivant;
    }

    // Si le véhicule n'existe pas encore, on l'ajoute en tête
    if (veh_courant == NULL) {
    
        veh_courant = creer_vehicule(vehicule_id, motif_trajet);
        veh_courant->suivant = accident->vehicules;
        accident->vehicules = veh_courant;
    }

    // Ajout de la victime en tête de la liste du véhicule 
    Victime *nouvelle_victime = creer_victime(type_usager, genre, age, gravite);
    nouvelle_victime->suivant = veh_courant->victimes;
    veh_courant->victimes = nouvelle_victime;

    return racine;
}

pNoeud rechercher_accident(pNoeud n, unsigned long long cle) {
    while (n != NULL && n->cle != cle) {
        if (cle < n->cle) {
            n = n->gauche;
        } else {
            n = n->droite;
        }
    }
    return n;
}


const char *libelle_motif_trajet(short motif) {
    switch (motif) {
        case 1:  return "Domicile - travail";
        case 2:  return "Domicile - école";
        case 3:  return "Courses";
        case 4:  return "Déplacement professionnel";
        case 5:  return "Loisirs";
        default: return (motif >= 6) ? "Autres" : "Non renseigné";
    }
}

const char *libelle_type_usager(unsigned char type) {
    switch (type) {
        case 1:  return "Conducteur";
        case 2:  return "Passager";
        case 3:  return "Piéton";
        default: return "Inconnu";
    }
}

const char *libelle_genre(unsigned char genre) {
    switch (genre) {
        case 1:  return "Masculin";
        case 2:  return "Féminin";
        default: return "Non relevé";
    }
}

const char *libelle_gravite(unsigned char gravite) {
    switch (gravite) {
        case 1:  return "Indemne";
        case 2:  return "Tué";
        case 3:  return "Blessé grave";
        case 4:  return "Blessé léger";
        default: return "Inconnue";+
    }
}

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
            
                printf("%u ans", vic->age);
            }
            printf(" | Genre : %s | Gravité : %s\n", libelle_genre(vic->genre), libelle_gravite(vic->gravite));
            vic = vic->suivant;
        }
        veh = veh->suivant;
    }
    printf("====================================================\n");
}

void liberer_victimes(Victime *tete) {
    while (tete != NULL) {
        Victime *suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void liberer_vehicules(Vehicule *tete) {
    while (tete != NULL) {
        Vehicule *suivant = tete->suivant;
        liberer_victimes(tete->victimes);
        free(tete);
        tete = suivant;
    }
}

void liberer_avl(pNoeud racine) {
    if (racine == NULL) {
        return;
    }
    liberer_avl(racine->gauche);
    liberer_avl(racine->droite);
    liberer_vehicules(racine->vehicules);
    free(racine);
}

static int decouper_colonnes(char *ligne, char *colonnes[], int max_colonnes) {
    int nb = 0;
    char *debut = ligne;
    ligne[strcspn(ligne, "\r\n")] = '\0';

    while (nb < max_colonnes) {
        colonnes[nb++] = debut;
        char *sep = strchr(debut, ';');
        if (sep == NULL) {
            break;
        }
        *sep = '\0';
        debut = sep + 1;
    }
    return nb;
}

static unsigned long long construire_cle(const char *annee_str, const char *collision_id_str) {
    char tampon[32];
    snprintf(tampon, sizeof(tampon), "%s%s", annee_str, collision_id_str);
    return strtoull(tampon, NULL, 10);
}

static pNoeud charger_avl_csv(const char *chemin_fichier) {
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



