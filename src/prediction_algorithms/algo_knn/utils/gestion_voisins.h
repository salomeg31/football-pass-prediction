#ifndef GESTION_VOISINS_H
#define GESTION_VOISINS_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "../structures/voisins.h"
#include "gestion_vecteurs.h"
#include "../structures/database_knn.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


voisins create_list(int indice, double distance);
void delete_list(voisins lc);
void print_list(voisins lc);
void inserer_voisin(voisins *pl, voisins voisin_insere);
void supprimer_premier(voisins *pl);
int insertion_list(voisins *pl, int r, int k, database db, int i, vector input);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


/*
Entrees: indice ind d'un voisin, distance dist au point de recherche
Sortie: une cellule de liste contenant l'indice et la distance du voisin
*/
voisins create_list(int indice, double distance) {
    voisins new = malloc(sizeof(struct s_cellule));
    assert(new != NULL);
    new->indice = indice;
    new->distance = distance;
    new->next = NULL;

    return new;
}


/*
Entrees: une liste de voisins lc
Sortie: aucune, libère la mémoire occupée par la liste lc
*/
void delete_list(voisins lc) {
    while (lc != NULL) {
        struct s_cellule* cell_temp = lc->next;
        free(lc);
        lc = cell_temp;
    }
}


/*
Entrees: une liste de voisins lc
Sortie: aucune, affiche les voisins de la liste lc avec leur indice et leur distance
*/
void print_list(voisins lc) {
    if (lc == NULL) {
        printf("[]");
    }
    else {
        struct s_cellule* pointeur = lc;
        printf("[ ");
        // affiche tous les voisins sauf le dernier
        while (pointeur->next != NULL) {
            printf("{i: %d, ", pointeur->indice);
            printf("d: %f}; ", pointeur->distance);
            pointeur = pointeur->next;
        }
        // affiche le dernier voisin
        printf("{i: %d, ", pointeur->indice);
        printf("d: %f} ", pointeur->distance);
        printf("]");
    }
}


/*
Entrees: pointeur vers une liste de voisins pl, voisin voisin_insere à insérer
Sortie: aucune, insère le candidat dans la liste en respectant l'ordre décroissant des distances
*/
void inserer_voisin(voisins* pl, voisins voisin_insere) {
    voisins pointeur = *pl;

    if (pointeur->distance < voisin_insere->distance) {
        voisin_insere->next = *pl;
        *pl = voisin_insere;
    }
    else {
        while (pointeur->next != NULL && pointeur->next->distance > voisin_insere->distance) {
            pointeur = pointeur->next;
        }
        voisin_insere->next = pointeur->next;
        pointeur->next = voisin_insere;
    }
}


/*
Entrees: pointeur vers une liste de voisins pl
Sortie: aucune, supprime et libère le premier voisin de la liste
*/
void supprimer_premier(voisins* pl) {
    voisins ancienne_tete = *pl;
    *pl = (*pl)->next;
    free(ancienne_tete);
}


/*
Entrees: pointeur vers une liste de voisins pl, nombre actuel r de voisins, nombre maximal k de voisins, base db, indice i du voisin à insérer, vecteur input
Sortie: nombre de voisins dans la liste après insertion, au maximum k
*/
int insertion_list(voisins* pl, int r, int k, database db, int i, vector input) {
    vector vect_insere = db->datas[i].vector;
    double dist = distance(vect_insere, input);
    voisins voisin_insere = create_list(i, dist);

    if (r < k) {
        inserer_voisin(pl, voisin_insere);
        return r + 1;
    }
    else {
        if (dist < (*pl)->distance) {
            inserer_voisin(pl, voisin_insere);
            supprimer_premier(pl);
        }
        else {
            free(voisin_insere);
        }

        return k;
    }
}


#endif