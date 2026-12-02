/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "fonctions_knn/algorithme_knn.h"
#include "fonctions_knn/evaluation_knn.h"


/* ================================================== */
/* PROGRAMME PRINCIPAL */
/* ================================================== */


/*
Entrees: aucune
Sortie: affiche les taux d'erreur et de réussite pour différentes tailles de bases d'entrainement
*/
int main() {

  for (int i = 0; i < nb_tailles; i++) {
    int ntrain = tailles_train[i];
    int ntest = n_dbtest;

    printf("\n====================\n");
    printf("Base d'entrainement : %d\n", ntrain);
    printf("Base de test : %d\n", ntest);
    printf("====================\n");

    int** mat_conf = create_mat_conf(ntrain, ntest, k);

    if (mat_conf == NULL) {
      printf("Impossible de creer la matrice de confusion.\n");
      return EXIT_FAILURE;
    }

    float taux_erreur = calcul_taux(mat_conf, ntest);

    printf("Taux d'erreur : %.2f %%\n", taux_erreur * 100);
    printf("Taux de reussite : %.2f %%\n", (1 - taux_erreur) * 100);

    libere_mat(mat_conf);
  }

  return 0;
}