#ifndef DATABASE_KNN_H
#define DATABASE_KNN_H


struct vector_s
{
    int taille;      /* taille egale au nombre de criteres */
    double* content; /* tableau d'éléments contenant les valeurs des criteres */
};
typedef struct vector_s* vector;


struct classified_data_s
{
    vector vector; /* le vecteur regroupant les valeurs pour chaque critere*/
    int class;     /* sa classe */
};


struct database_s
{
    int size;                        /* taille du jeu de données */
    struct classified_data_s* datas; /* tableau contenant les données classifiées */
};
typedef struct database_s* database;


#endif
