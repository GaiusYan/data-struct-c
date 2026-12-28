#include "liste.h"
#include <stdlib.h>
#include <stdio.h>


size_t longueur(Liste l) {
	return l->taille;
}

// À vous de compléter le reste !


Liste liste_vide() {
	Liste l = malloc(sizeof(struct TableauDynamique));
	l-> taille = 0;
	l-> capacite = 8;
	l->tableau = malloc(l -> capacite *  sizeof(type_base));
	return l;
}


void liberer_liste(Liste l) {
	free(l->tableau);
	free(l);
}

void ajouter_en_fin(Liste l, type_base x) {

	if (l -> capacite == l -> taille) {
		l-> capacite = l-> capacite * 2;
		l->tableau = realloc(l->tableau, l -> capacite * sizeof(type_base));
	}
	l->tableau[l->taille] = x;
	l->taille++;
}

void supprimer_dernier(Liste l) {
	if (l -> taille > 0) {
		l->taille--;
	}
}

type_base element(Liste l, int pos) {

	if (pos < 0) {
		pos = longueur(l) + pos;
	}

	if (pos >= l -> taille) {
		printf("Dépasse la taille");
		exit(-1);
	}
	return l -> tableau[pos];
}

void modifier(Liste l, int pos, type_base nouvelle_valeur) {

	if (pos >= l -> taille) {
		printf("Dépasse la taille");
		exit(-1);
	}

	l -> tableau[pos] = nouvelle_valeur;
}



void echanger(Liste l, int pos1, int pos2) {
	if (pos1 >= l -> taille || pos2 >= l -> taille) {
		printf("Attention");
		exit(-1);
	}

	type_base temp = l ->tableau[pos1];
	l ->tableau[pos1] = l ->tableau[pos2];
	l ->tableau[pos2] = temp;
}

type_base* rechercher(Liste l, type_base x) {

	for (int i = 0; i < longueur(l); i++) {
		if (l->tableau[i] == x) {
			return &l->tableau[i];
		}
	}

	return NULL;
}


void inserer(Liste l, int pos, type_base x) {

	if (l -> capacite == l -> taille) {
		l->capacite = l->capacite * 2;
		l->tableau = realloc(l->tableau, l->capacite * sizeof(type_base));
	}

	for (int i = longueur(l); i > pos; i--) {
		l -> tableau[i] = l -> tableau[i - 1];
	}

	l -> tableau[pos] = x;
	l->taille++;

}


void supprime_element(Liste l, type_base x) {
	size_t j = 0;
	for (int i = 0; i < longueur(l); i++) {
		if (l ->tableau[i] != x) {
			l->tableau[j] = l ->tableau[i];
			j++;
		}
	}
	l -> taille = j;
}



void trier(Liste l) {
	for (int i = 1; i < longueur(l); i++) {
		int j = i;
		while (j > 0 && l ->tableau[j - 1] > l ->tableau[j]) {
			type_base temp = l ->tableau[j - 1];
			l ->tableau[j - 1] = l ->tableau[j];
			l ->tableau[j] = temp;
			j--;
		}
	}
}
