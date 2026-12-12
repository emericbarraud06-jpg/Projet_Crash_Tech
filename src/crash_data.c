#include "crash_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


pNoeud rotationgauche(pNoeud n) {
    if (n == NULL || n->droite == NULL) {
        return n;
    }
    pNoeud pivot = n->droite;      // Le fils droit devient la nouvelle racine du sous-arbre
    int anc_a = n->equilibre;      // Sauvegarde de l'ancien équilibre de n
    int anc_p = pivot->equilibre;  // Sauvegarde de l'ancien équilibre du pivot

    // Réorganisation des pointeurs 
    n->droite = pivot->gauche;
    pivot->gauche = n;

    // Mise à jour mathématique des facteurs d'équilibre 
    n->equilibre = anc_a - 1;
    if (anc_p > 0) {
        n->equilibre = n->equilibre - anc_p;
    }
    pivot->equilibre = anc_p - 1;
    if (n->equilibre < 0) {
        pivot->equilibre = pivot->equilibre + n->equilibre;
    }
    return pivot;
}

pNoeud rotationdroite(pNoeud n) {
    if (n == NULL || n->gauche == NULL) {
        return n;
    }
    pNoeud pivot = n->gauche;      // Le fils gauche devient la nouvelle racine du sous-arbre
    int anc_a = n->equilibre;
    int anc_p = pivot->equilibre;

    n->gauche = pivot->droite;
    pivot->droite = n;

    // Maj des facteurs d'équilibre 
    n->equilibre = anc_a + 1;
    if (anc_p < 0) {
        n->equilibre = n->equilibre - anc_p;
    }
    pivot->equilibre = anc_p + 1;
    if (n->equilibre > 0) {
        pivot->equilibre = pivot->equilibre + n->equilibre;
    }
    return pivot;
}

pNoeud doublerotationgauche(pNoeud n) {
    if (n != NULL && n->droite != NULL) {
        n->droite = rotationdroite(n->droite);
        n = rotationgauche(n);
    }
    return n;
}

pNoeud doublerotationdroite(pNoeud n) {
    if (n != NULL && n->gauche != NULL) {
        n->gauche = rotationgauche(n->gauche);
        n = rotationdroite(n);
    }
    return n;
}

pNoeud equilibreAVL(pNoeud n) {
    if (n == NULL) {
        return NULL;
    }
    if (n->equilibre >= 2) {
        // Trop lourd à droite : rotation simple si le fils droit penche à droite, double sinon 
        if (n->droite != NULL && n->droite->equilibre >= 0) {
            return rotationgauche(n);
        } else {
            return doublerotationgauche(n);
        }
    } else if (n->equilibre <= -2) {
        // Trop lourd à gauche : rotation simple si le fils gauche penche à gauche, double sinon 
        if (n->gauche != NULL && n->gauche->equilibre <= 0) {
            return rotationdroite(n);
        } else {
            return doublerotationdroite(n);
        }
    }
    return n;
}


// CRÉATION DES MAILLONS EN MÉMOIRE (Victime, Véhicule, AVL)

Victime *creer_victime(int type_usager, int genre, int age, int gravite) { // definition de la chaine des victimes du vehicule (2eme chaine)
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

Vehicule *creer_vehicule(char *vehicule_id, int motif_trajet) { //definition chaine des vehicules de l'accident (1ere chaien)
    Vehicule *veh = malloc(sizeof(Vehicule));
    if (veh == NULL) {
        exit(1);
    }
    // Copie de l'identifiant texte caractère par caractère (max 7 caractères + '\0')
    int i = 0;
    while (vehicule_id[i] != '\0' && i < 7) {
        veh->vehicule_id[i] = vehicule_id[i];
        i++;
    }
    veh->vehicule_id[i] = '\0';

    veh->motif_trajet = motif_trajet;
    veh->victimes = NULL; //Future chaine victimes
    veh->suivant = NULL;
    return veh;
}

pNoeud creer_noeud_accident(unsigned long long cle) { // definition de l'AVL noeud accidents
    pNoeud noeud = malloc(sizeof(NoeudAccident));
    if (noeud == NULL) {
        exit(1);
    }
    noeud->cle = cle;
    noeud->vehicules = NULL; //Future chaine vehicule
    noeud->gauche = NULL;
    noeud->droite = NULL;
    noeud->equilibre = 0;
    return noeud;
}


 //INSERTION DANS L'AVL ET LES LISTES CHAÎNÉES

// Cherche la clé dans l'arbre ; si elle n'existe pas, crée le nœud et rééquilibre en remontant.
// *h vaut 1 si la hauteur du sous-arbre a augmenté après l'insertion, 0 sinon.
// *noeud_cible récupère l'adresse du nœud de l'accident pour lui accrocher les chaines véhicules et victimes. 
pNoeud inserer_ou_recuperer_noeud(pNoeud n, unsigned long long cle, int *h, pNoeud *noeud_cible) {
    if (n == NULL) {
        *noeud_cible = creer_noeud_accident(cle);
        *h = 1;
        return *noeud_cible;
    }

    if (cle < n->cle) {
        n->gauche = inserer_ou_recuperer_noeud(n->gauche, cle, h, noeud_cible);
        if (*h != 0) {
            n->equilibre -= 1; 
            if (n->equilibre == 0) {
                *h = 0;        
            } else if (n->equilibre == -2) {
                n = equilibreAVL(n);
                *h = 0;        
            }
        }
    } else if (cle > n->cle) {
        n->droite = inserer_ou_recuperer_noeud(n->droite, cle, h, noeud_cible);
        if (*h != 0) {
            n->equilibre += 1; 
            if (n->equilibre == 0) {
                *h = 0;
            } else if (n->equilibre == 2) {
                n = equilibreAVL(n);
                *h = 0;
            }
        }
    } else {
        // L'accident existe déjà dans l'arbre, on récupère juste son adresse sans créer de doublon 
        *noeud_cible = n;
        *h = 0;
    }

    return n;
}

pNoeud ajouter_donnee_accident(pNoeud racine, unsigned long long cle, char *vehicule_id, int motif_trajet, int type_usager, int genre, int age, int gravite) {
    pNoeud accident = NULL;
    int h = 0;

    // Cherche l'accident dans l'AVL ou crée son nœud s'il n'existe pas encore
    racine = inserer_ou_recuperer_noeud(racine, cle, &h, &accident);

    // Parcourt les véhicules déjà associés à cet accident
    Vehicule *veh_courant = accident->vehicules;
    while (veh_courant != NULL && strcmp(veh_courant->vehicule_id, vehicule_id) != 0) {
        veh_courant = veh_courant->suivant;
    }

    // Crée le véhicule s'il est nouveau
    if (veh_courant == NULL) {
        veh_courant = creer_vehicule(vehicule_id, motif_trajet);
        veh_courant->suivant = accident->vehicules;
        accident->vehicules = veh_courant;
    } 
    else if (veh_courant->motif_trajet <= 0 && motif_trajet > 0) {
        veh_courant->motif_trajet = motif_trajet;
    }

    // Ajoute la victime en tête de la liste chaînée du véhicule
    Victime *nouvelle_victime = creer_victime(type_usager, genre, age, gravite);
    nouvelle_victime->suivant = veh_courant->victimes;
    veh_courant->victimes = nouvelle_victime;

    return racine;
}


//RECHERCHE ET LIBÉRATION MÉMOIRE

// Descend dans l'arbre binaire de recherche jusqu'à trouver la clé ou atteindre NULL 
pNoeud rechercher_accident(pNoeud n, unsigned long long cle) {  // Simple fonction de compararaison de la clé
    while (n != NULL && n->cle != cle) {
        if (cle < n->cle) {
            n = n->gauche;
        } else {
            n = n->droite;
        }
    }
    return n;
}

void liberer_victimes(Victime *tete) { // si fin de programme, on libere la memoire de la chaine victime
    while (tete != NULL) {
        Victime *suivant = tete->suivant; // Sauvegarde le suivant AVANT de détruire tete
        free(tete);
        tete = suivant;
    }
}

void liberer_vehicules(Vehicule *tete) { // liberation chaine vehicule
    while (tete != NULL) {
        Vehicule *suivant = tete->suivant;
        liberer_victimes(tete->victimes); // Vide d'abord les victimes de ce véhicule
        free(tete);
        tete = suivant;
    }
}

void liberer_avl(pNoeud racine) { // liberation AVL (parcours postfixe gauche, droite, puis racine)
    if (racine == NULL) {
        return;
    }
    liberer_avl(racine->gauche);
    liberer_avl(racine->droite);
    liberer_vehicules(racine->vehicules);
    free(racine);
}


//OUTILS DE DÉCOUPAGE CSV ET CONSTRUCTION DE CLÉ
 
int decouper_colonnes(char *ligne, char *colonnes[], int max_colonnes) { // pour delimitter chaque colonne graçe aux ';' + pour fonction age et year
    int nb = 0;  //Nombre de colonne extraites
    colonnes[nb++] = ligne; // La 1re colonne commence tout au début de la ligne (colonnes[] = contenu de la colonne)

    for (int i = 0; ligne[i] != '\0'; i++) {           //Parcours caractère par caractère 
        if (ligne[i] == '\n' || ligne[i] == '\r') {    //Suppression du retour à la ligne
            ligne[i] = '\0';                           // Supprime le retour à la ligne à la fin( nettoie la derniere colonne)
            break;
        }
        if (ligne[i] == ';' && nb < max_colonnes) {    //Decoupage de la ligne sans depasser de la ligne( nb< maxcolonne) 
            ligne[i] = '\0';                           // Coupe la chaîne à l'endroit du ';'
            colonnes[nb++] = &ligne[i + 1];            // La colonne suivante démarre juste après
        }
    }
    return nb;
}

unsigned long long texte_vers_entier(char *str) { // pour passer les caracteres de l'annee et de l'id en chiffre pour la clé, + pour fonction age et year
    unsigned long long resultat = 0;
    for (int i = 0; str[i] >= '0' && str[i] <= '9'; i++) {
        resultat = resultat * 10 + (str[i] - '0'); // soustraire '0' donne directement la valeur du caractere en chiffre
    }
    return resultat;
}

unsigned long long construire_cle(char *annee_str, char *collision_id_str) { // on crée la clé unique
    unsigned long long annee = texte_vers_entier(annee_str);
    unsigned long long id = texte_vers_entier(collision_id_str);
    // Multiplier l'année par 100 000 000 décale de 8 zéros à gauche pour coller l'ID (ex: 200500000004)
    return annee * 100000000ULL + id;
}




