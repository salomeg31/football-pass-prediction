#ifndef JEU_DONNEES_H
#define JEU_DONNEES_H


/* Type des vecteurs de booléens */
struct bool_vec_s {
    bool *contenu; /* un tableau de booléens */
    int dim;       /* la taille du tableau contenu */
};
typedef struct bool_vec_s bool_vec;

/* Type des données classifiées */
struct donnee_c_s {
    bool_vec donnee; /* la donnée */
    int classe;      /* sa classe */
};
typedef struct donnee_c_s *donnee_c;

/* Type des jeux de données classifiées */
struct jeu_donnees_c_s {
    donnee_c *contenu; /* un tableau de données classifiées */
    int taille;        /* sa taille */
    double *criteres;  /* valeurs ou on a decide de couper au critere i */
};
typedef struct jeu_donnees_c_s jeu_donnees_c;
/* Hyp : les données sont toutes de même dimension. */


#endif
