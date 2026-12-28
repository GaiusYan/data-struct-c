#include "liste_chainee.h"
#include <stdlib.h>
#include <stdio.h>

ListeChainee liste_chainee_vide() {
    return NULL;
}


ListeChainee ajouter_debut(ListeChainee l, type_base x) {
    ListeChainee nouvelle_liste_chainee = malloc(sizeof(struct Noeud));
    nouvelle_liste_chainee -> valeur = x;
    nouvelle_liste_chainee -> suivant = l;
    return nouvelle_liste_chainee;
}


void liberer_liste_chainee(ListeChainee l) {
    while (l != NULL) {
        ListeChainee temp = l -> suivant;
        free(l);
        l = temp;
    }
}

ListeChainee rechercher_lc(ListeChainee l, type_base x) {
    while ( l != NULL ) {
        if (l -> valeur == x) {
            return l;
        }
        l = l -> suivant;
    }
    return NULL;
}

ListeChainee supprimer_lc(ListeChainee l, type_base x) {

    ListeChainee precedent = liste_chainee_vide();
    ListeChainee courant = l;

    while (courant != NULL) {
        if (courant -> valeur == x) {
            if (precedent == NULL) {
                l = courant -> suivant;
            } else
                precedent -> suivant = courant -> suivant;
            free(courant);
            return l;
        }
        precedent = courant;
        courant = courant -> suivant;
    }

    printf("Erreur");
    exit(EXIT_FAILURE);
}


type_base extraire_premier(ListeChainee* adr_l) {
    ListeChainee premiere_chainee =  *adr_l;
    type_base premiere_valeur = premiere_chainee -> valeur;
    *adr_l = premiere_chainee -> suivant;
    free(premiere_chainee);
    return premiere_valeur;
}


Liste liste_chainee_vers_liste(ListeChainee l) {
    Liste liste = liste_vide();
    ListeChainee courant= l;
    while ( courant != NULL) {
        ajouter_en_fin(liste, courant -> valeur);
        courant = courant -> suivant;
    }
    return liste;
}

