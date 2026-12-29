#include <stddef.h>

#include "union_find.h"
#include <stdlib.h>
#include <stdio.h>
#include "ensemble.h"
#include "liste_chainee.h"

Partition initialiser_partition(size_t nombre_elements) {
    Partition p = malloc(sizeof(struct UnionFind ));
    p -> parent = liste_vide();
    p -> taille_arbre = liste_vide();
    p -> nombre_elements = nombre_elements;
    p -> nombre_ensembles = nombre_elements;

    for (int i = 0; i < nombre_elements; i++) {
        ajouter_en_fin(p -> parent, i);
        ajouter_en_fin(p -> taille_arbre, 1);
    }

    return p;
}


void ajouter_singleton(Partition p) {
    ajouter_en_fin(p -> parent, (type_base) p -> nombre_ensembles);
    ajouter_en_fin(p -> taille_arbre, 1);
    p -> nombre_elements++;
    p -> nombre_ensembles++;
}

size_t nombre_elements(Partition p) {
    return p -> nombre_elements;
}

size_t nombre_ensembles(Partition p) {
    return p -> nombre_ensembles;
}


void liberer_partition(Partition p) {
    liberer_liste(p -> parent);
    liberer_liste(p -> taille_arbre);
    free(p);
}

int trouver(Partition p, int x) {

    if (x >= nombre_elements(p) && x < 0) {
        printf("Error...");
        exit(EXIT_FAILURE);
    }

    int depart = x;

    while (element(p -> parent, x) != x) {
        x = element(p -> parent, x);
    }

    const int racine = x;

    while (element(p -> parent, depart) != depart) {
        const int suivant = element(p -> parent, depart);
        modifier(p -> parent, depart,racine);
        depart = suivant;
    }

    return racine;
}


bool meme_ensemble(Partition p, int x, int y) {
    if (trouver(p,x) == trouver(p,y))
        return true;
    return false;
}


size_t taille(Partition p, size_t x) {
    size_t racine = trouver(p,x);
    return element(p -> taille_arbre, (type_base) racine);
}


void unir(Partition p, int x, int y) {

    int chef_x = trouver(p,x);
    int chef_y = trouver(p,y);

    if (chef_x == chef_y) {
        return;
    }

    size_t taille_x = element(p -> taille_arbre, chef_x);
    size_t taille_y = element(p -> taille_arbre, chef_y);

    if (taille_x > taille_y) {
        modifier(p -> parent, chef_y, chef_x);
    }else {
        modifier(p -> parent, chef_x, chef_y);
    }
    modifier(p -> taille_arbre, chef_x, chef_x + chef_y);
    p -> nombre_ensembles--;
}



int composante_connexe(Liste l, type_base sommets) {
    Partition partition = initialiser_partition(sommets);
    size_t nombre_partition = 0;

    for (int i = 0; i < longueur(l); i += 2) {
        unir(partition, element(l, i), element(l, i + 1));
    }

    nombre_partition = partition -> nombre_ensembles;
    liberer_partition(partition);

    return (int)nombre_partition;
}