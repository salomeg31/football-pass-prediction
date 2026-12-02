/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "structures/database_knn.h"
#include "utils/traitement_csv_knn.h"
#include "utils/gestion_vecteurs.h"
#include "utils/gestion_bdd_knn.h"
#include "structures/voisins.h"
#include "utils/gestion_voisins.h"
#include "fonctions_knn/algorithme_knn.h"
#include "fonctions_knn/evaluation_knn.h"


/* ================================================== */
/* TESTS */
/* ================================================== */


/*
Entrees: aucune
Sortie: un vecteur de taille 3 contenant (2, 2, 2)
*/
vector creer_prem_vect() {
    vector vect = create_zero_vector(3);
    vect->content[0] = 2;
    vect->content[1] = 2;
    vect->content[2] = 2;
    return vect;
}


/*
Entrees: aucune
Sortie: un vecteur de taille 3 contenant (2, 2, 0)
*/
vector creer_deux_vect() {
    vector vect = create_zero_vector(3);
    vect->content[0] = 2;
    vect->content[1] = 2;
    vect->content[2] = 0;
    return vect;
}


/*
Entrees: aucune
Sortie: un vecteur de taille 3 contenant (2, 2, 1)
*/
vector creer_trois_vect() {
    vector vect = create_zero_vector(3);
    vect->content[0] = 2;
    vect->content[1] = 2;
    vect->content[2] = 1;
    return vect;
}


/*
Entrees: aucune
Sortie: aucune, teste la création, l'affichage et la suppression de vecteurs ainsi que le calcul de distance
*/
void test_vecteur() {
    vector vecteur_vide = create_zero_vector(0);
    vector premier_vect = creer_prem_vect();
    vector deuxieme_vect = creer_deux_vect();

    print_vector(vecteur_vide);
    print_vector(premier_vect);
    print_vector(deuxieme_vect);

    printf("%f", distance(premier_vect, deuxieme_vect));

    delete_vector(premier_vect);
    delete_vector(deuxieme_vect);
    delete_vector(vecteur_vide);
}


/*
Entrees: aucune
Sortie: aucune, teste la création, l'affichage et la suppression de bases de données
*/
void test_database() {
    database base_vide = create_empty_database(0);
    database premiere_base = create_empty_database(2);

    vector prem_vect = creer_prem_vect();
    vector deux_vect = creer_deux_vect();

    premiere_base->datas[0].vector = prem_vect;
    premiere_base->datas[0].class = 0;
    premiere_base->datas[1].vector = deux_vect;
    premiere_base->datas[1].class = 1;

    print_database(base_vide);
    print_database(premiere_base);

    delete_database(base_vide);
    delete_database(premiere_base);
}


/*
Entrees: aucune
Sortie: aucune, teste la création, l'affichage et la suppression de listes de voisins
*/
void test_liste() {
    voisins liste = create_list(3, 2);
    voisins cell2 = create_list(2, 34);
    liste->next = cell2;

    print_list(liste);
    delete_list(liste);
}


/*
Entrees: aucune
Sortie: aucune, teste l'insertion de voisins, la recherche des plus proches voisins et la classification
*/
void test_insert_et_part4() {
    database premiere_base = create_empty_database(3);

    vector prem_vect = creer_prem_vect();
    vector deux_vect = creer_deux_vect();
    vector trois_vect = creer_trois_vect();

    premiere_base->datas[0].vector = prem_vect;
    premiere_base->datas[0].class = 0;
    premiere_base->datas[1].vector = deux_vect;
    premiere_base->datas[1].class = 1;
    premiere_base->datas[2].vector = trois_vect;
    premiere_base->datas[2].class = 1;

    voisins liste_cand = create_list(0, 3);
    voisins cell2 = create_list(1, 1);
    liste_cand->next = cell2;
    voisins *point_liste = &liste_cand;

    print_database(premiere_base);

    // cas ou r < k tests bons
    insertion_list(point_liste, 2, 10, premiere_base, 0, deux_vect);
    print_list(liste_cand);

    // cas ou r = k tests bons
    /*
    insertion_list(point_liste, 2, 2, premiere_base, 0, deux_vect);
    print_list(liste_cand); */

    voisins knn = pproche(premiere_base, 3, deux_vect);
    print_list(knn);
    printf("\n");
    printf("La classe majoritaire de knn est %d \n",
           classifier_voisins(premiere_base, knn));
    printf("Fonction classify: la classe majoritaire parmi les kppv est %d",
           classify(premiere_base, 3, deux_vect));

    delete_list(liste_cand);
    delete_list(knn);
    delete_database(premiere_base);
}


/*
Entrees: aucune
Sortie: aucune, teste la création et l'affichage de la matrice de confusion
*/
void test_mat_confusion() {
    int **mat_conf = create_mat_conf(1000, 342, 3);
    if (mat_conf != NULL)
    {
        affiche_matrice(mat_conf);
        libere_mat(mat_conf);
    }
}


/* ================================================== */
/* PROGRAMME PRINCIPAL */
/* ================================================== */


/*
Entrees: aucune
Sortie: effectue les tests
*/
int main() {
    test_mat_confusion();
}