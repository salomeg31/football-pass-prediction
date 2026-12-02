#ifndef CONSTANTES_KNN_H
#define CONSTANTES_KNN_H


#define NBCRIT 2
#define DATABASE_FILE_PATH "../../../data/db_generated/test.csv"
int nb_classes = 2; // nb de classes (0 ou 1)
int k = 160; // nb de plus proches voisins qu'on veut prendre en compte, a faire varier
int tailles_train[] = {7000}; // taille de la base de donnees qu'on va entrainer
int nb_tailles = 1;
int n_dbtest = 3000;

#endif