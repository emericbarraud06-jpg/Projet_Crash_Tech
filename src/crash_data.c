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
    n->equilibre = n->equilibre - anc_p;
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

Victime *creer_victime(int type_usager,int genre, int age,int gravite) { //definition de la chaine victime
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

pNoeud creer_noeud_accident(unsigned long long cle) { //definition de l'AVL noeud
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

    // 1. Cherche l'accident dans l'AVL ou crée son nœud s'il n'existe pas encore 
    racine = inserer_ou_recuperer_noeud(racine, cle, &h, &accident);

    // 2. Parcourt les véhicules déjà associés à cet accident 
    Vehicule *veh_courant = accident->vehicules;
    while (veh_courant != NULL && strcmp(veh_courant->vehicule_id, vehicule_id) != 0) {
        veh_courant = veh_courant->suivant;
    }

    // 3. Crée le véhicule s'il est nouveau, ou corrige son motif s'il valait 0 
    if (veh_courant == NULL) {
        veh_courant = creer_vehicule(vehicule_id, motif_trajet);
        veh_courant->suivant = accident->vehicules;
        accident->vehicules = veh_courant;
    } else if (veh_courant->motif_trajet <= 0 && motif_trajet > 0) {
        veh_courant->motif_trajet = motif_trajet;
    }

    // 4. Ajoute la victime en tête de la liste chaînée du véhicule 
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



void liberer_victimes(Victime *tete) { //si fin de programme, on libere la memoire de la chaine victime
    while (tete != NULL) {
        Victime *suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void liberer_vehicules(Vehicule *tete) { //liberation chaine vehicule
    while (tete != NULL) {
        Vehicule *suivant = tete->suivant;
        liberer_victimes(tete->victimes);
        free(tete);
        tete = suivant;
    }
}

void liberer_avl(pNoeud racine) { //liberation avl
    if (racine == NULL) {
        return;
    }
    liberer_avl(racine->gauche);
    liberer_avl(racine->droite);
    liberer_vehicules(racine->vehicules);
    free(racine);
}

int decouper_colonnes(char *ligne, char *colonnes[], int max_colonnes) { //pour delimitter chaque colonne et donc accidents
    int nb = 0;
    colonnes[nb++] = ligne;

    for (int i = 0; ligne[i] != '\0'; i++) {
        if (ligne[i] == '\n' || ligne[i] == '\r') {
            ligne[i] = '\0';
            break;
        }
        if (ligne[i] == ';' && nb < max_colonnes) {
            ligne[i] = '\0';
            colonnes[nb++] = &ligne[i + 1];
        }
    }
    return nb;
}

unsigned long long texte_vers_entier(const char *str) { //pour passer les letres du vehicule id en chiffre pour la clé apres
    unsigned long long resultat = 0;
    for (int i = 0; str[i] >= '0' && str[i] <= '9'; i++) {
        resultat = resultat * 10 + (str[i] - '0');          //soustraire '0' donne directement la valeur du caractere en chiffre
    }
    return resultat;
}

unsigned long long construire_cle(const char *annee_str, const char *collision_id_str) { //on crée la clé unique
    unsigned long long annee = texte_vers_entier(annee_str);
    unsigned long long id = texte_vers_entier(collision_id_str);
    return annee * 100000000ULL + id;
}






