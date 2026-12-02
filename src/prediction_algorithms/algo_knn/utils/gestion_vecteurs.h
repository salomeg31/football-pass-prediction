#ifndef GESTION_VECTEURS_H
#define GESTION_VECTEURS_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "../structures/database_knn.h"
#include "../constantes_knn.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


vector create_zero_vector(int n);
void delete_vector(vector v);
void print_vector(vector v);
double distance(vector u, vector v);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


/*
Entrees: taille n du vecteur
Sortie: un vecteur de taille n initialisé avec des 0
*/
vector create_zero_vector(int n) {
    // creation d'un tableau de 0
    double *tableau = NULL;
    if (n > 0) {
        tableau = malloc(sizeof(double) * n);
        assert(tableau != NULL);

        for (int i = 0; i < n; i++) {
            tableau[i] = 0;
        }
    }

    // creation du nouveau vecteur
    vector new = malloc(sizeof(struct vector_s));
    assert(new != NULL);
    new->taille = n;
    new->content = tableau;

    return new;
}


/*
Entrees: un vecteur v
Sortie: aucune, libère la mémoire occupée par le vecteur v
*/
void delete_vector(vector v) {
    free(v->content);
    free(v);
}


/*
Entrees: un vecteur v
Sortie: aucune, affiche le contenu du vecteur v
*/
void print_vector(vector v) {
    if (v->taille == 0) {
        printf("() ");
    }
    else {
        printf("(");
        for (int i = 0; i < v->taille - 1; i++) {
            printf("%f, ", v->content[i]);
        }
        printf("%f) ", v->content[v->taille - 1]);
    }
}


/*
Entrees: deux vecteurs u et v de même taille
Sortie: la distance euclidienne entre u et v
*/
double distance(vector u, vector v) {
    double distance_sans_racine = 0;

    for (int i = 0; i < u->taille; i++) {
        double coord_u = u->content[i];
        double coord_v = v->content[i];
        distance_sans_racine += (coord_u - coord_v) * (coord_u - coord_v);
    }

    return sqrt(distance_sans_racine);
}


#endif