#ifndef TRANSFORM_TO_JEU_DONNEES_H
#define TRANSFORM_TO_JEU_DONNEES_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "tri_fusion.h"
#include "../structures/jeu_donnees.h"
#include "../fonctions_arbres/traitement_arbres_d.h"
#include "../constantes_arbres.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


int *val_crit(int **base, int num_crit, int t);
double *val_moyenne(int **base, int num_crit, int t);
void free_tab_int(int **tab, int t);
void free_tab_bool(bool **tab, int t);
bool **tab_j_moyenne(int **base, double *moyennes, int num_crit, int t);
jeu_donnees_c conv_tableau_base(int **base, bool **tab_bool, int taille_bool, int t);
double mini_entropie(int **base, int num_crit, int t);
bool **tab_bool_final(int **base, double *crit, int t);
jeu_donnees_c transf_tab_base(int **base, int t, double *criteres);
double *calcule_criteres(int **base, int t);
int **copie_base(int **base, int debut, int t);
jeu_donnees_c init_base(int t);
void libere_base(jeu_donnees_c base);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


// Entrées : base : tableau contenant les données, num_crit : indice du critère étudié, t : nombre de données
// Sorties : tableau contenant les valeurs de ce critère
int *val_crit(int **base, int num_crit, int t) {
    // retourne toutes les valeurs prises dans ce critère
    int *val = malloc(sizeof(int) * t);
    assert(val != NULL);
    for (int i = 0; i < t; i++) {
        val[i] = base[i][num_crit];
    }
    return val;
}


// Entrées : base : tableau contenant les données, num_crit : indice du critère étudié, t : nombre de données
// Sorties : tableau des moyennes entre les valeurs successives triées
double *val_moyenne(int **base, int num_crit, int t) {
    // retourne le tableau des valeurs moyennes pour le critere num_crit
    assert(t >= 2);
    int *tab_val = val_crit(base, num_crit, t);
    int *val_trie = tri_fusion(tab_val, t);
    double *moyennes = malloc(sizeof(double) * (t - 1));
    assert(moyennes != NULL);

    for (int i = 0; i < (t - 1); i++) {
        moyennes[i] = ((double)val_trie[i] + val_trie[i + 1]) / 2.0;
    }

    free(tab_val);
    free(val_trie);
    return moyennes;
}


// Entrées : tab : tableau d’entiers à libérer, t : nombre de lignes
// Sorties : libération de la mémoire occupée par le tableau
void free_tab_int(int **tab, int t) {
    for (int i = 0; i < t; i++) {
        free(tab[i]);
    }
    free(tab);
}


// Entrées : tab : tableau de booléens à libérer, t : nombre de lignes
// Sorties : libération de la mémoire occupée par le tableau
void free_tab_bool(bool **tab, int t) {
    for (int i = 0; i < t; i++) {
        free(tab[i]);
    }
    free(tab);
}


// Entrées : base : tableau contenant les données, moyennes : seuils voisins, num_crit : indice du critère étudié, t : nombre de données
// Sorties : tableau de booléens indiquant si chaque valeur est supérieure ou égale à chaque seuil
bool **tab_j_moyenne(int **base, double *moyennes, int num_crit, int t) {
    // creer le tableau tab ou tab[i][j] correspond à true si tableau[i][num_crit] est superieur ou egal a moyennes[j]
    bool **tab = malloc(sizeof(bool *) * t);
    assert(tab != NULL);
    for (int i = 0; i < t; i++) {
        tab[i] = malloc(sizeof(bool) * (t - 1));
        assert(tab[i] != NULL);
        for (int j = 0; j < (t - 1); j++) {
            tab[i][j] = (base[i][num_crit] >= moyennes[j]);
        }
    }
    return tab;
}


// Entrées : base : tableau contenant les données et leurs classes, tab_bool : tableau des valeurs booléennes, taille_bool : dimension des vecteurs booléens, t : nombre de données
// Sorties : jeu de données classifiées contenant les données transformées
jeu_donnees_c conv_tableau_base(int **base, bool **tab_bool, int taille_bool, int t) {
    /* convertie une base sous forme de tableau en base de structure jeu_donnees_c,
    la derniere colonne du tableau correspond a la classe,
    les autres valeurs sont des booleens,
    la premiere ligne correspond au critere */
    jeu_donnees_c base_jdc;
    base_jdc.taille = t;
    base_jdc.criteres = NULL;
    base_jdc.contenu = malloc(t * sizeof(donnee_c));
    assert(base_jdc.contenu != NULL);
    for (int i = 0; i < t; i++) {
        base_jdc.contenu[i] = malloc(sizeof(struct donnee_c_s));
        assert(base_jdc.contenu[i] != NULL);
        base_jdc.contenu[i]->classe = base[i][nb_crit];
        base_jdc.contenu[i]->donnee.contenu = tab_bool[i];
        base_jdc.contenu[i]->donnee.dim = taille_bool;
    }
    return base_jdc;
}


// Entrées : base : tableau contenant les données et leurs classes, num_crit : indice du critère étudié, t : nombre de données d’entraînement
// Sorties : seuil qui minimise l’entropie pour le critère étudié
double mini_entropie(int **base, int num_crit, int t) {
    // retourne la valeur la plus adaptee pour couper le critere
    double *moyennes = val_moyenne(base, num_crit, t);
    bool **bool_moyenne = tab_j_moyenne(base, moyennes, num_crit, t);
    jeu_donnees_c base_jdc = conv_tableau_base(base, bool_moyenne, (t - 1), t);

    // cherche l'ind qui minimise l'entropie
    int ind_min = 0;
    float entropie_min = entropie_disjonction_i(base_jdc, 0);
    for (int i = 1; i < (t - 1); i++) {
        float entropie_i = entropie_disjonction_i(base_jdc, i);
        if (entropie_i < entropie_min) {
            entropie_min = entropie_i;
            ind_min = i;
        }
    }

    double seuil = moyennes[ind_min];

    for (int i = 0; i < base_jdc.taille; i++) {
        free(base_jdc.contenu[i]);
    }
    free(base_jdc.contenu);
    free(moyennes);
    free_tab_bool(bool_moyenne, t);

    return seuil;
}


// Entrées : base : tableau contenant les données, crit : seuil retenu pour chaque critère, t : nombre de données
// Sorties : tableau de booléens représentant les données transformées
bool **tab_bool_final(int **base, double *crit, int t) {
    // retourne le tableau de booleen ou tab_bool[i][j] est true si la valeur de la donnee i pour le critere j est superieure ou egal à la valeur de seuil choisi
    bool **tab_bool = malloc(sizeof(bool *) * t);
    assert(tab_bool != NULL);
    for (int i = 0; i < t; i++) {
        tab_bool[i] = malloc(sizeof(bool) * nb_crit);
        assert(tab_bool[i] != NULL);
        for (int j = 0; j < nb_crit; j++) {
            tab_bool[i][j] = (base[i][j] >= crit[j]);
        }
    }
    return tab_bool;
}


// Entrées : base : tableau contenant les données, t : nombre de données, criteres : seuils calculés uniquement sur le jeu d’entraînement
// Sorties : jeu de données classifiées après transformation avec les seuils fournis
jeu_donnees_c transf_tab_base(int **base, int t, double *criteres) {
    // retourne la base de donnees finale en utilisant les seuils calcules sur le jeu d'entrainement
    double *criteres_copie = malloc(sizeof(double) * nb_crit);
    assert(criteres_copie != NULL);
    for (int i = 0; i < nb_crit; i++) {
        criteres_copie[i] = criteres[i];
    }
    bool **tab_bool = tab_bool_final(base, criteres, t);
    jeu_donnees_c base_final = conv_tableau_base(base, tab_bool, nb_crit, t);
    base_final.criteres = criteres_copie;
    return base_final;
}


// Entrées : base : jeu d’entraînement brut, t : nombre de données d’entraînement
// Sorties : tableau des seuils optimaux calculés uniquement à partir du jeu d’entraînement
double *calcule_criteres(int **base, int t) {
    double *criteres = malloc(sizeof(double) * nb_crit);
    assert(criteres != NULL);
    for (int num_crit = 0; num_crit < nb_crit; num_crit++) {
        criteres[num_crit] = mini_entropie(base, num_crit, t);
    }
    return criteres;
}


// Entrées : base : tableau brut, debut : première ligne à copier, t : nombre de lignes à copier
// Sorties : copie indépendante des t lignes demandées
int **copie_base(int **base, int debut, int t) {
    int **copie = malloc(sizeof(int *) * t);
    assert(copie != NULL);
    for (int i = 0; i < t; i++) {
        copie[i] = malloc(sizeof(int) * (nb_crit + 1));
        assert(copie[i] != NULL);
        for (int j = 0; j < nb_crit + 1; j++) {
            copie[i][j] = base[debut + i][j];
        }
    }
    return copie;
}


// Entrées : t : taille du jeu de données à initialiser
// Sorties : jeu de données vide de taille t avec ses tableaux alloués
jeu_donnees_c init_base(int t) {
    jeu_donnees_c res;
    res.taille = t;
    res.criteres = malloc(sizeof(double) * nb_crit);
    res.contenu = malloc(t * sizeof(donnee_c));
    assert(res.criteres != NULL);
    assert(res.contenu != NULL);
    return res;
}


// Entrées : base : jeu de données à libérer
// Sorties : libération de la mémoire occupée par le jeu de données
void libere_base(jeu_donnees_c base) {
    free(base.criteres);
    for (int i = 0; i < base.taille; i++) {
        free(base.contenu[i]->donnee.contenu);
        free(base.contenu[i]);
    }
    free(base.contenu);
}


#endif