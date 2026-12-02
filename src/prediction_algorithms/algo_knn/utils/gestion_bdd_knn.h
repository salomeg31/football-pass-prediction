#ifndef GESTION_BDD_KNN_H
#define GESTION_BDD_KNN_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "../structures/database_knn.h"
#include "gestion_vecteurs.h"
#include "../constantes_knn.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


database create_empty_database(int n);
void delete_database(database b);
void print_database(database b);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


/*
Entrees: taille n de la base
Sortie: une base de taille n vide
*/
database create_empty_database(int n) {
    database data_vide = malloc(sizeof(struct database_s));
    assert(data_vide != NULL);
    data_vide->size = n;
    data_vide->datas = NULL;

    if (n > 0) {
        data_vide->datas = malloc(n * sizeof(struct classified_data_s));
        assert(data_vide->datas != NULL);
        for (int i = 0; i < n; i++) {
            data_vide->datas[i].vector = NULL;
        }
    }

    return data_vide;
}


/*
Entrees: une base b
Sortie: aucune, libère la mémoire occupée par la base b et ses vecteurs
*/
void delete_database(database b) {
    for (int i = 0; i < b->size; i++) {
        // libère l'espace des vecteurs contenues dans les données classifiées
        if (b->datas[i].vector != NULL) {
            delete_vector(b->datas[i].vector);
        }
    }

    // libère l'espace du tableau datas puis de la base elle-meme
    free(b->datas);
    free(b);
}


/*
Entrees: une base b
Sortie: aucune, affiche le contenu de la base b
*/
void print_database(database b) {
    // traitement de la base vide
    if (b->size == 0) {
        printf("{} \n");
    }
    // traitement des autres cas
    else {
        printf("{ \n");
        // affiche toutes les données
        for (int i = 0; i < b->size; i++) {
            // donnee a traiter
            struct classified_data_s donnee = b->datas[i];
            // affichage du vecteur
            print_vector(donnee.vector);
            // affichage de la classe
            printf(" -> %d \n", donnee.class);
        }
        printf("}");
    }
}


#endif