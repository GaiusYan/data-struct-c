#include "file_priorite.h"

bool est_plus_petit_par_defaut(type_base x, type_base y) {
    return x < y;
}


FilePriorite file_priorite_vide() {
    FilePriorite file_priorite = malloc(sizeof(struct TasBinaire));
    file_priorite -> valeurs = liste_vide();
    return file_priorite;
}


void liberer_file_priorite(FilePriorite f) {
    liberer_liste(f -> valeurs);
    free(f);
}

size_t longueur_file_priorite(FilePriorite f) {
    return longueur(f -> valeurs);
}


size_t position_enfant_gauche(size_t pos) {
    return 2 * pos - 1;
}
size_t position_enfant_droit(size_t pos) {
    return 2 * pos;
}

size_t position_parent(size_t pos) {
    return (pos - 1) / 2;
}

type_base minimum(FilePriorite f) {
    return element(f -> valeurs, 0);
}

void ajouter_file_priorite(FilePriorite f, type_base x) {

}