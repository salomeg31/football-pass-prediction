#ifndef TRAITEMENT_CSV_KNN_H
#define TRAITEMENT_CSV_KNN_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "../structures/database_knn.h"
#include "../utils/gestion_bdd_knn.h"
#include "../utils/gestion_vecteurs.h"
#include "../constantes_knn.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


int lire_ligne_csv(FILE *f, int *id, double *dist_eucl, double *dist_avant, int *classe);
int base_input(int n, database *p_db_train, int m, database *p_db_test);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


/*
Entrees: fichier CSV, pointeurs vers l'id, les distances et la classe
Sortie: 1 si la ligne est correctement lue, 0 sinon
*/
int lire_ligne_csv(FILE* f, int* id, double* dist_eucl, double* dist_avant, int* classe) {
    return fscanf(f, "%d,%lf,%lf,%d", id, dist_eucl, dist_avant, classe) == 4;
}


/*
Entrees: taille n de la base d'entrainement, pointeur vers la base d'entrainement, taille m de la base de test, pointeur vers la base de test
Sortie: 1 si les deux bases ont été correctement remplies, 0 en cas d'erreur
*/
int base_input(int n, database* p_db_train, int m, database* p_db_test) {
    // crée une bd d'entrainement avec les n premières données du fichier
    // crée une bd de test avec les m dernières données du fichier

    if (p_db_train == NULL || p_db_test == NULL || n <= 0 || m <= 0) {
        printf("Parametres invalides pour la lecture des bases\n");
        return 0;
    }

    *p_db_train = NULL;
    *p_db_test = NULL;
    FILE* f = fopen(DATABASE_FILE_PATH, "r");

    if (f == NULL) {
        printf("Le fichier n'a pas pu etre ouvert\n");
        return 0;
    }

    database db_train = create_empty_database(n);
    database db_test = create_empty_database(m);

    // Initialise les pointeurs pour pouvoir nettoyer les bases en cas d'erreur.
    for (int i = 0; i < n; i++) {
        db_train->datas[i].vector = NULL;
    }
    for (int i = 0; i < m; i++) {
        db_test->datas[i].vector = NULL;
    }

    int id;
    double dist_eucl;
    double dist_avant;
    int classe;

    // On ignore la première ligne du CSV
    char ligne[256];
    if (fgets(ligne, sizeof(ligne), f) == NULL) {
        printf("Erreur lors de la lecture de l'en-tete du CSV\n");
        goto erreur_lecture;
    }

    // Base d'entrainement
    for (int j = 0; j < n; j++) {
        if (!lire_ligne_csv(f, &id, &dist_eucl, &dist_avant, &classe)) {
            printf("Erreur lors de la lecture de la base d'entrainement\n");
            goto erreur_lecture;
        }

        if (classe < 0 || classe >= nb_classes) {
            printf("Classe invalide dans la base d'entrainement\n");
            goto erreur_lecture;
        }

        vector v = create_zero_vector(NBCRIT);
        v->content[0] = dist_eucl;
        v->content[1] = dist_avant;

        db_train->datas[j].vector = v;
        db_train->datas[j].class = classe;
    }

    // Base de test fixe : les m dernières données suivant la base d'entrainement 
    for (int j = 0; j < m; j++) {
        if (!lire_ligne_csv(f, &id, &dist_eucl, &dist_avant, &classe)) {
            printf("Erreur lors de la lecture de la base de test\n");
            goto erreur_lecture;
        }

        if (classe < 0 || classe >= nb_classes) {
            printf("Classe invalide dans la base de test\n");
            goto erreur_lecture;
        }

        vector v = create_zero_vector(NBCRIT);
        v->content[0] = dist_eucl;
        v->content[1] = dist_avant;

        db_test->datas[j].vector = v;
        db_test->datas[j].class = classe;
    }

    fclose(f);

    *p_db_train = db_train;
    *p_db_test = db_test;
    return 1;

erreur_lecture:
    fclose(f);

    for (int i = 0; i < n; i++) {
        if (db_train->datas[i].vector != NULL) {
            delete_vector(db_train->datas[i].vector);
        }
    }
    for (int i = 0; i < m; i++) {
        if (db_test->datas[i].vector != NULL) {
            delete_vector(db_test->datas[i].vector);
        }
    }

    free(db_train->datas);
    free(db_train);
    free(db_test->datas);
    free(db_test);

    return 0;
}


#endif