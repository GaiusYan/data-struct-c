#include "file_priorite.h"


FilePriorite file_priorite_vide() {
    FilePriorite file_priorite = malloc(sizeof(struct TasBinaire));
    file_priorite -> valeurs = liste_vide();
}