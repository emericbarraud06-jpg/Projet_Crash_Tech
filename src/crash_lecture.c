const char *libelle_motif_trajet(int motif) {
    switch (motif) {
        case 1:  return "Domicile - travail";
        case 2:  return "Domicile - école";
        case 3:  return "Courses";
        case 4:  return "Déplacement professionnel";
        case 5:  return "Loisirs";
        default: if (motif >= 6) {
                    return "Autres";
                }
        return "Non renseigné";
    }
}


const char *libelle_type_usager(int type) {
    switch (type) {
        case 1:  return "Conducteur";
        case 2:  return "Passager";
        case 3:  return "Piéton";
        default: return "Inconnu";
    }
}

const char *libelle_genre(int genre) {
    switch (genre) {
        case 1:  return "Masculin";
        case 2:  return "Féminin";
        default: return "Non relevé";
    }
}

const char *libelle_gravite(int gravite) {
    switch (gravite) {
        case 1:  return "Indemne";
        case 2:  return "Tué";
        case 3:  return "Blessé grave";
        case 4:  return "Blessé léger";
        default: return "Inconnue";+
    }
}
