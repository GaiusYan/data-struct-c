#include "liste.h"
#include "liste.c"
#include "benchmark.h"
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "liste_chainee.h"
#include "liste_chainee.c"
#include "ensemble.h"
#include "ensemble.c"
#include "union_find.h"
#include "union_find.c"
#include "verification_fonctions_union_find.c"


void test_nombre_amoureux(size_t (*votre_fonction) (Liste), size_t taille ){

	// Je commence par construire une liste aléatoire de la bonne taille :
	Liste l = liste_vide();

	int base = -taille/2 + (taille/2 % 2) + 1;
	int x = base;
	size_t sol = 0;

	ajouter_en_fin(l,x);

	for(size_t i = 1; i < taille ; i++){

		if ( rand() % 2 == 0 || abs(x) > INT_MAX / 8 ) {
			base += 2*(1 + rand() % 3);
			x = base;
			if (rand() % 2 == 0 && abs(x) < INT_MAX / 8){
				x *= 2;
			}
		}
		else{
			x *= 2;
			sol++;
		}

		size_t j = rand() % (i+1);
		ajouter_en_fin(l,x);
		modifier(l,i,element(l,j));
		modifier(l,j,x);
	}

	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);

	// Je teste votre fonction ici :
	assert( votre_fonction(l) == sol );

	clock_gettime(CLOCK_MONOTONIC, &end);
	long int elapsed_time_ns = (end.tv_sec - start.tv_sec) * 1000000000 + (end.tv_nsec - start.tv_nsec);
	printf("Temps d'exécution (pour une taille %ld): %f secondes \n", taille, elapsed_time_ns/1000.0/1000.0/1000.0);

	liberer_liste(l);
}

int main(){

	/** À décommenter pour tester ! (Il faudra que vous rajoutiez des tests vous-même.) **/
	
	Liste l = liste_vide();
	
	assert(longueur(l) == 0);
	
	ajouter_en_fin(l,4);
	ajouter_en_fin(l,8);
	
	assert(longueur(l) == 2);
	assert(element(l,0) == 4);
	assert(element(l,-1) == 8);
	modifier(l,0,9);
	assert(element(l,0) == 9);
	echanger(l,0,1);
	assert(element(l,1) == 9);
	assert(element(l,0) == 8);
	inserer(l,0,2);
	assert(element(l,0) == 2);
	assert(element(l,2) == 9);
	assert(element(l,1) == 8);



	Liste liste = liste_vide();
	ajouter_en_fin(liste,5);
	ajouter_en_fin(liste,7);
	ajouter_en_fin(liste,5);
	ajouter_en_fin(liste,3);

	supprime_element(l,5);
	//assert(element(liste,0) == 7);
	//assert(element(liste,1) == 3);
	//assert(longueur(liste) == 2);


	// Trie
	Liste ma_liste = liste_vide();
	ajouter_en_fin(ma_liste,4);
	ajouter_en_fin(ma_liste,2);
	ajouter_en_fin(ma_liste,3);
	trier(ma_liste);
	assert(element(ma_liste,0) == 2);
	assert(element(ma_liste,1) == 3);
	assert(element(ma_liste,2) == 4);



	ListeChainee liste_chainee = liste_chainee_vide();
	liste_chainee = ajouter_debut(liste_chainee,3);
	liste_chainee = ajouter_debut(liste_chainee,7);
	assert(liste_chainee -> valeur == 7 );
	assert(liste_chainee -> suivant -> valeur == 3);


	Ensemble ensemble = ensemble_vide();
	ajouter(ensemble,5);
	ajouter(ensemble,13);
	ajouter(ensemble,-2);
	assert(appartient(ensemble,5));
	assert(appartient(ensemble,-2));
	assert(ensemble -> taille == 3);



	test_nombre_amoureux(liste_amoureux,1000);
	//test_nombre_amoureux(liste_amoureux_sans_ensemble,1000);


	Partition partition = initialiser_partition(4);
	assert(partition -> nombre_ensembles == 4);
	assert(trouver(partition,2)== 2);
	unir(partition, 1,0);
	assert(trouver(partition,0) == trouver(partition,1));
	assert(partition -> nombre_ensembles == 3);

	//[4,0,2,1,2,4,1,5,3,6,1,0,0,2]

	Liste liste_partition = liste_vide();
	ajouter_en_fin(liste_partition,4);
	ajouter_en_fin(liste_partition,0);
	ajouter_en_fin(liste_partition,2);
	ajouter_en_fin(liste_partition,1);
	ajouter_en_fin(liste_partition,2);
	ajouter_en_fin(liste_partition,4);
	ajouter_en_fin(liste_partition,1);
	ajouter_en_fin(liste_partition,5);
	ajouter_en_fin(liste_partition,3);
	ajouter_en_fin(liste_partition,6);
	ajouter_en_fin(liste_partition,1);
	ajouter_en_fin(liste_partition,0);
	ajouter_en_fin(liste_partition,0);
	ajouter_en_fin(liste_partition,2);
	size_t nombre_composant = composante_connexe(liste_partition, 7);
	assert(nombre_composant == 2);
	test_nombre_composantes(composante_connexe,1000);

	size_t position_cycle = detection_cycle(liste_partition,7);
	//printf("%d",position_cycle);
	assert(position_cycle == 5);
	test_apparition_premier_cycle(detection_cycle, 1000);
	return EXIT_SUCCESS;
}
