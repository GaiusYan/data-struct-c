#include "ensemble.h"

#include <stdio.h>
#include <stdlib.h>

Ensemble ensemble_vide() {
    Ensemble ensemble = malloc (sizeof(struct TableHachage));
    ensemble -> taille = 0;
    ensemble  -> nb_alveoles = 8;
    ensemble -> A = (0.25 + 0.5) * (double) rand () / (double) RAND_MAX;
    ensemble -> table = malloc(ensemble -> nb_alveoles * sizeof(ListeChainee));

    for (int i = 0; i < ensemble -> nb_alveoles; i++) {
        ensemble -> table[i] = NULL;
    }
    return ensemble;
}


void ajouter(Ensemble e, type_base x) {
    if (!appartient(e,x)) {
        size_t alveole_x = alveole(e, x);
        e -> table[alveole_x] = ajouter_debut(e -> table[alveole_x], x);
        e -> taille++;
    }
}


size_t alveole(Ensemble e, type_base x) {
    long h = (long) e -> A * x *  e -> nb_alveoles;
    long r = h % (long)(e -> nb_alveoles);
    if (r < 0) r += (long)(e -> nb_alveoles);
    return r;
}


bool appartient(Ensemble e, type_base x) {
    size_t alveole_x = alveole(e, x);
    if (rechercher_lc(e  -> table[alveole_x], x) != NULL) {
        return true;
    }
    return false;
}


void supprimer(Ensemble e, type_base x) {
    size_t alveole_x = alveole(e, x);
    if (appartient(e, x)) {
        e -> table[alveole_x]  = supprimer_lc(e -> table[alveole_x], x);
        e -> taille--;
    }
    printf("Cette valeur n'existe pas\n");
    exit(EXIT_FAILURE);
}


void liberer_ensemble(Ensemble e) {
    for (int i = 0; i < e-> nb_alveoles; i++) {
        liberer_liste_chainee(e -> table[i]);
    }
    free (e -> table);
    free (e);
}


Liste ensemble_vers_liste(Ensemble e) {
    Liste liste = liste_vide();
    for (int i = 0; i < e-> nb_alveoles; i++) {
        ListeChainee courant = e -> table[i];
        while (courant != NULL) {
            ajouter_en_fin(liste, courant-> valeur);
            courant = courant -> suivant;
        }
    }
    return liste;
}

Ensemble liste_vers_ensemble(Liste l) {
    Ensemble ensemble = ensemble_vide();
    for (int i = 0; i < longueur(l); i++) {
        ajouter(ensemble,l -> tableau[i]);
    }
    return ensemble;
}


size_t liste_amoureux(Liste l) {
    Ensemble ensemble = liste_vers_ensemble(l);
    size_t compteur = 0;
    for (int i = 0; i < longueur(l); i++) {
        type_base x = element(l, i);
        if (x % 2 == 0) {
            if (appartient(ensemble, (x /2))) {
                compteur++;
            }
        }
    }
    liberer_ensemble(ensemble);
    return compteur;
}



size_t liste_amoureux_sans_ensemble(Liste l) {

    size_t compteur = 0;
    for (int i = 0; i < longueur(l); i++) {
        size_t x = element(l,i);
        for (int j = 0; j < longueur(l); j++) {
            if (x % 2 == 0)
                if (element(l, j) == x / 2) {
                    compteur++;
                    break;
                }
        }
    }
    return compteur;
}


