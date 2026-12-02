#ifndef EVALUATION_KNN_H
#define EVALUATION_KNN_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "../utils/traitement_csv_knn.h"
#include "../structures/database_knn.h"
#include "../utils/gestion_bdd_knn.h"
#include "../constantes_knn.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


int classify(database data, int k, vector input);

int **create_mat_conf(int ntrain, int ntest, int k);
void affiche_matrice(int **mat);
float calcul_taux(int **mat, int taille);
void libere_mat(int **mat);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


/*
Entrees: taille ntrain de la base d'entrainement, taille ntest de la base de test, nombre k de voisins
Sortie: matrice de confusion de taille nb_classes x nb_classes
*/
int** create_mat_conf(int ntrain, int ntest, int k) {
    // division des donnees
    database dtrain;
    database dtest;

    if (!base_input(ntrain, &dtrain, ntest, &dtest)) {
        return NULL;
    }

    // creation de la matrice initialisee de taille nb_classes x nb_classes
    int** matrice = malloc(sizeof(int*) * nb_classes);
    assert(matrice != NULL);

    for (int i = 0; i < nb_classes; i++) {
        matrice[i] = calloc(nb_classes, sizeof(int));
        assert(matrice[i] != NULL);
    }

    // recensement des donnees dans la base de test
    for (int i = 0; i < dtest->size; i++) {
        vector a_classe = dtest->datas[i].vector;
        int vrai_class = dtest->datas[i].class;
        int class_attribuee = classify(dtrain, k, a_classe);
        matrice[class_attribuee][vrai_class] += 1;
    }

    delete_database(dtrain);
    delete_database(dtest);

    return matrice;
}


/*
Entrees: matrice de confusion mat
Sortie: aucune, affiche la matrice de confusion
*/
void affiche_matrice(int** mat) {
    printf("Voici la matrice : \n");
    for (int i = 0; i < nb_classes; i++) {
        for (int j = 0; j < nb_classes; j++) {
            printf("%d \t", mat[i][j]);
        }
        printf("\n");
    }
}


/*
Entrees: matrice de confusion mat, nombre total de données testées taille
Sortie: taux d'erreur compris entre 0 et 1
*/
float calcul_taux(int** mat, int taille) {
    int nb_incorrect = mat[0][1] + mat[1][0];
    return 1.0 * nb_incorrect / taille;
}


/*
Entrees: matrice de confusion mat
Sortie: aucune, libère la mémoire occupée par la matrice mat
*/
void libere_mat(int** mat) {
    for (int i = 0; i < nb_classes; i++) {
        free(mat[i]);
    }
    free(mat);
}


#endif