/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils/importation_base.h"
#include "fonctions_arbres/traitement_arbres_d.h"
#include "utils/transform_to_jeu_donnees.h"
#include "fonctions_arbres/algo_arbres_d.h"
#include "structures/jeu_donnees.h"


/* ================================================== */
/* PROGRAMME PRINCIPAL */
/* ================================================== */


// Entrées : aucune
// Sorties : code de retour du programme
int main() {
  int **base = base_tableau();
  if (base == NULL) {
    return 1;
  }

  // separation du jeu de donnees brutes avant le calcul des seuils
  printf("taille %d \n", taille);
  int t_test = taille * 0.3;
  int t_train = taille - t_test;
  int **base_test_brute = copie_base(base, 0, t_test);
  int **base_train_brute = copie_base(base, t_test, t_train);

  // calcul des seuils uniquement sur le jeu d'entrainement
  double *criteres = calcule_criteres(base_train_brute, t_train);
  jeu_donnees_c base_train = transf_tab_base(base_train_brute, t_train, criteres);
  jeu_donnees_c base_test = transf_tab_base(base_test_brute, t_test, criteres);

  // creation de l'arbre
  darbre mon_arbre = id3(base_train);
  float taux = taux_reussite(mon_arbre, base_test, t_test);
  printf("Le taux de reussite est de %f \n", taux);

  // liberation des donnees
  free(criteres);
  libere_base(base_test);
  libere_base(base_train);
  free_tab_int(base_test_brute, t_test);
  free_tab_int(base_train_brute, t_train);
  free_tab_int(base, taille);
  libere_darbre(mon_arbre);
  return 0;
}
