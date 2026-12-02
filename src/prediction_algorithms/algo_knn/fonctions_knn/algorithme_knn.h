#ifndef ALGORITHME_KNN_H
#define ALGORITHME_KNN_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "../structures/voisins.h"
#include "../structures/database_knn.h"
#include "../utils/gestion_voisins.h"
#include "../utils/gestion_vecteurs.h"
#include "../constantes_knn.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


voisins pproche(database data, int k, vector input);
int *compter_classes(database db, voisins lc);
int classe_majoritaire(int *occ_class);
int classifier_voisins(database db, voisins lc);
int classify(database data, int k, vector input);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


/*
Entrees: base de données data, nombre k de voisins recherchés, vecteur input
Sortie: liste des k plus proches voisins de input, triée par distance décroissante
*/
voisins pproche(database data, int k, vector input) {
    voisins kpv = create_list(0, distance(input, data->datas[0].vector)); // on suppose que il existe au moins une donnée dans la base
    int taille_kpv = 1;

    for (int i = 1; i < data->size; i++) {
        taille_kpv = insertion_list(&kpv, taille_kpv, k, data, i, input);
    }

    return kpv;
}


/*
Entrees: base de données db, liste de voisins lc
Sortie: tableau contenant le nombre d'occurrences de chaque classe
*/
int* compter_classes(database db, voisins lc) {
    int* occ_class = malloc(sizeof(int) * nb_classes);
    assert(occ_class != NULL);

    // initialisation du tableau avec des 0
    for (int i = 0; i < nb_classes; i++) {
        occ_class[i] = 0;
    }

    // remplissage du tableau
    voisins pt = lc;
    while (pt != NULL) {
        int classe_vect = db->datas[pt->indice].class;
        occ_class[classe_vect] += 1;
        pt = pt->next;
    }

    return occ_class;
}


/*
Entrees: tableau contenant le nombre d'occurrences de chaque classe
Sortie: indice de la classe majoritaire par un algo de recherche de maximum
*/
int classe_majoritaire(int* occ_class) {
    int ind_max = 0;

    for (int i = 0; i < nb_classes; i++) {
        if (occ_class[i] > occ_class[ind_max]) {
            ind_max = i;
        }
    }

    return ind_max;
}


/*
Entrees: base de données db, liste de voisins lc
Sortie: classe majoritaire parmi les voisins de la liste lc
*/
int classifier_voisins(database db, voisins lc) {
    int* occ_class = compter_classes(db, lc);
    int classe = classe_majoritaire(occ_class);

    free(occ_class);

    return classe;
}


/*
Entrees: base de données data, nombre k de voisins recherchés, vecteur input
Sortie: classe prédite pour le vecteur input
*/
int classify(database data, int k, vector input) {
    voisins kppv = pproche(data, k, input);
    int class_maj = classifier_voisins(data, kppv);
    delete_list(kppv);

    return class_maj;
}


#endif