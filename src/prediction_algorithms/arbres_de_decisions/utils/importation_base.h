#ifndef IMPORTATION_BASE_H
#define IMPORTATION_BASE_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "../constantes_arbres.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


int lire_ligne_csv(FILE *f, int *id, double *dist_eucl, double *dist_avant, int *classe);
int **base_tableau();


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


// Entrées : f : fichier CSV ouvert en lecture, id : adresse de stockage de l’identifiant, dist_eucl : adresse de stockage de la distance euclidienne, dist_avant : adresse de stockage de la distance horizontale, classe : adresse de stockage de la classe
// Sorties : 1 si une ligne a été correctement lue, 0 sinon
int lire_ligne_csv(FILE *f, int *id, double *dist_eucl, double *dist_avant, int *classe) {
    return fscanf(f, "%d,%lf,%lf,%d", id, dist_eucl, dist_avant, classe) == 4;
}


// Entrées : aucune
// Sorties : tableau contenant les données du fichier CSV, NULL en cas d’erreur ; met également à jour la variable globale taille
int **base_tableau() {
    // Ouverture du fichier pour compter les données
    FILE *p = fopen("../../../data/db_generated/test.csv", "r");
    if (p == NULL) {
        printf("Le fichier n'a pas pu etre ouvert\n");
        return NULL;
    }

    // Saut de la première ligne (en-têtes du CSV)
    char ligne[256];
    if (fgets(ligne, sizeof(ligne), p) == NULL) {
        fclose(p);
        return NULL;
    }

    // Comptage des lignes
    taille = 0;
    int id;
    double dist_eucl;
    double dist_avant;
    int classe;

    while (lire_ligne_csv(p, &id, &dist_eucl, &dist_avant, &classe)) {
        taille++;
    }
    fclose(p);

    // Réouverture du fichier pour lire les données
    p = fopen("../../../data/db_generated/test.csv", "r");
    if (p == NULL) {
        printf("Le fichier n'a pas pu etre ouvert\n");
        return NULL;
    }

    // Saut de la première ligne (en-têtes du CSV)
    if (fgets(ligne, sizeof(ligne), p) == NULL) {
        fclose(p);
        return NULL;
    }

    // Allocation du tableau
    int **data_tableau = malloc(sizeof(int *) * taille);
    if (data_tableau == NULL) {
        fclose(p);
        return NULL;
    }

    for (int i = 0; i < taille; i++) {
        data_tableau[i] = malloc(sizeof(int) * (nb_crit + 1));
        if (data_tableau[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(data_tableau[j]);
            }
            free(data_tableau);
            fclose(p);
            return NULL;
        }
    }

    // Lecture des données
    for (int i = 0; i < taille; i++) {
        if (!lire_ligne_csv(p, &id, &dist_eucl, &dist_avant, &classe)) {
            printf("Erreur lors de la lecture de la ligne %d\n", i + 2);
            for (int j = 0; j < taille; j++) {
                free(data_tableau[j]);
            }
            free(data_tableau);
            fclose(p);
            return NULL;
        }

        data_tableau[i][0] = (int)dist_eucl;
        data_tableau[i][1] = (int)dist_avant;
        data_tableau[i][nb_crit] = classe;
    }

    fclose(p);
    return data_tableau;
}


#endif