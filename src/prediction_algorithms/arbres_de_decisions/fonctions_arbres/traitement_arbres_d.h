#ifndef TRAITEMENT_ARBRES_H
#define TRAITEMENT_ARBRES_H


/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "../structures/jeu_donnees.h"
#include "../constantes_arbres.h"
#include "../structures/arbres.h"

/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


void print_jeu(jeu_donnees_c base, int t);
void print_tab(int **d_tab, int t);
darbre cree_feuille(int classe);
darbre cree_noeud(int i, darbre faux, darbre vrai);
bool est_feuille(darbre da);
void libere_darbre(darbre da);
int lit_darbre(darbre da, bool_vec d);
bool sont_egaux(darbre da1, darbre da2);
int est_uniforme(darbre da);
void complete_profil(jeu_donnees_c jdc, int profil[K]);
int jdc_est_uniforme(jeu_donnees_c jdc);
float entropie(jeu_donnees_c jdc);
int nb_vrai(int ind, jeu_donnees_c jeu);
void partitionne_jdc(jeu_donnees_c jdc, int i, jeu_donnees_c *jdc_i_faux, jeu_donnees_c *jdc_i_vrai);
int minimiseur_entropie(jeu_donnees_c jdc, bool_vec utilisees);
float entropie_disjonction_i(jeu_donnees_c jdc, int i);
int classe_majoritaire(jeu_donnees_c jdc);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


// Entrées : base : jeu de données à afficher, t : nombre de données à afficher
// Sorties : affichage du jeu de données dans la console
void print_jeu(jeu_donnees_c base, int t) {
    printf("\t");
    for (int i = 0; i < nb_crit; i++) {
        printf("%f \t", base.criteres[i]);
    }
    printf("classe \n");
    for (int i = 0; i < t; i++) {
        printf("%d \t", i);
        for (int j = 0; j < nb_crit; j++) {
            printf("%d \t", base.contenu[i]->donnee.contenu[j]);
        }
        printf("%d \n", base.contenu[i]->classe);
    }
}


// Entrées : d_tab : tableau contenant les données à afficher, t : nombre de lignes à afficher
// Sorties : affichage du tableau dans la console
void print_tab(int **d_tab, int t) {
    for (int i = 0; i < t; i++) {
        for (int j = 0; j < (nb_crit + 1); j++) {
            printf("%d \t", d_tab[i][j]);
        }
        printf("\n");
    }
}


// Entrées : classe : classe associée à la feuille
// Sorties : nouvelle feuille contenant la classe indiquée
darbre cree_feuille(int classe) {
    darbre feuille = malloc(sizeof(struct darbre_noeud_s));
    assert(feuille != NULL);
    feuille->classe = classe;
    feuille->i = -1;
    feuille->faux = NULL;
    feuille->vrai = NULL;
    return feuille;
}


// Entrées : i : indice du critère de séparation, faux : sous-arbre pour false, vrai : sous-arbre pour true
// Sorties : nouveau nœud contenant les deux sous-arbres
darbre cree_noeud(int i, darbre faux, darbre vrai) {
    darbre noeud = malloc(sizeof(struct darbre_noeud_s));
    assert(noeud != NULL);
    noeud->classe = -1;
    noeud->faux = faux;
    noeud->vrai = vrai;
    noeud->i = i;
    return noeud;
}


// Entrées : da : arbre à examiner
// Sorties : true si l’arbre est une feuille, false sinon
bool est_feuille(darbre da) {
    // testee: retourne si l'arbre est une feuille
    return da->classe != (-1);
}


// Entrées : da : arbre à libérer
// Sorties : libération de la mémoire occupée par l’arbre et ses sous-arbres
void libere_darbre(darbre da) {
    // testee: libere l'arbre
    if (!est_feuille(da)) {
        libere_darbre(da->faux);
        libere_darbre(da->vrai);
    }
    free(da);
}


// Entrées : da : arbre de décision à parcourir, d : vecteur de booléens à classifier
// Sorties : classe prédite pour le vecteur
int lit_darbre(darbre da, bool_vec d) {
    // testee : lit la classe d'un vecteur avec un tableau de booleen donne
    if (est_feuille(da)) {
        return da->classe;
    }
    else {
        if (d.contenu[da->i]) {
            return lit_darbre(da->vrai, d);
        }
        else {
            return lit_darbre(da->faux, d);
        }
    }
}


// Entrées : da1 et da2 : arbres à comparer
// Sorties : true si les deux arbres sont identiques, false sinon
bool sont_egaux(darbre da1, darbre da2) {
    return (da1->classe == da2->classe && (da1->classe >= 0 || (da1->i == da2->i && sont_egaux(da1->vrai, da2->vrai) && sont_egaux(da1->faux, da2->faux))));
}


// Entrées : da : arbre à examiner
// Sorties : classe commune des feuilles si elles ont toutes la même classe, -1 sinon
int est_uniforme(darbre da) {
    // testee : test si tous les elements de l'arbre ont la meme forme
    if (est_feuille(da)) {
        return da->classe;
    }
    else {
        int uni_g = est_uniforme(da->faux);
        int uni_d = est_uniforme(da->vrai);
        if (uni_d == (-1) || uni_g == (-1) || uni_d != uni_g) {
            return (-1);
        }
        else {
            return uni_g;
        }
    }
}


// Entrées : jdc : jeu de données classifiées, profil : tableau destiné à recevoir les effectifs de chaque classe
// Sorties : remplissage de profil avec le nombre de données de chaque classe
void complete_profil(jeu_donnees_c jdc, int profil[K]) {
    // testee: retourne le tableau ou t[i] represente le nombre d'elements de classe i dans le jeu de donnees
    for (int i = 0; i < K; i++) {
        profil[i] = 0;
    }
    for (int i = 0; i < jdc.taille; i++) {
        donnee_c donnee = jdc.contenu[i];
        profil[donnee->classe] = profil[donnee->classe] + 1;
    }
}


// Entrées : jdc : jeu de données classifiées
// Sorties : classe commune à toutes les données si le jeu est uniforme, -1 sinon
int jdc_est_uniforme(jeu_donnees_c jdc) {
    // testee : test si tous les elements d'un jeu de donnees sont de la meme classe
    int profil[K];
    complete_profil(jdc, profil);
    for (int i = 0; i < K; i++) {
        if (profil[i] == jdc.taille) {
            return i;
        }
    }
    return (-1);
}


// Entrées : jdc : jeu de données classifiées
// Sorties : entropie du jeu de données
float entropie(jeu_donnees_c jdc) {
    // testee: retourne l'entropie d'un jeu de donnees
    int profil[K];
    float entropie = 0;
    complete_profil(jdc, profil);
    for (int i = 0; i < K; i++) {
        if (profil[i] != 0) {
            float proba = (float)profil[i] / jdc.taille;
            entropie = entropie - (proba)*log(proba);
        }
    }
    return entropie;
}


//  Entrées : ind : indice du critère étudié, jeu : jeu de données classifiées
//  Sorties : nombre de données dont la valeur du critère est true
int nb_vrai(int ind, jeu_donnees_c jeu) {
    int cpt = 0;
    for (int j = 0; j < jeu.taille; j++) {
        if (jeu.contenu[j]->donnee.contenu[ind]) {
            cpt++;
        }
    }
    return cpt;
}


// Entrées : jdc : jeu de données à partitionner, i : indice du critère, jdc_i_faux : adresse du jeu recevant les données false, jdc_i_vrai : adresse du jeu recevant les données true
// Sorties : remplissage des deux jeux de données partitionnés
void partitionne_jdc(jeu_donnees_c jdc, int i, jeu_donnees_c *jdc_i_faux, jeu_donnees_c *jdc_i_vrai) {
    // partitionne un jeu de donnees: dans jdc_vrai toutes les donnees repondant vrai au critere xi et dans faux les autres
    int nb_v = nb_vrai(i, jdc);
    (*jdc_i_vrai).taille = nb_v;
    (*jdc_i_vrai).contenu = malloc(sizeof(donnee_c) * nb_v);
    (*jdc_i_faux).taille = jdc.taille - nb_v;
    (*jdc_i_faux).contenu = malloc(sizeof(donnee_c) * (jdc.taille - nb_v));
    int cpt_v = 0;
    int cpt_f = 0;
    for (int j = 0; j < jdc.taille; j++) {
        if (jdc.contenu[j]->donnee.contenu[i]) {
            (*jdc_i_vrai).contenu[cpt_v] = jdc.contenu[j];
            cpt_v++;
        }
        else {
            (*jdc_i_faux).contenu[cpt_f] = jdc.contenu[j];
            cpt_f++;
        }
    }
}


// Entrées : jdc : jeu de données à partitionner, i : indice du critère utilisé
// Sorties : entropie pondérée des deux sous-jeux obtenus
float entropie_disjonction_i(jeu_donnees_c jdc, int i) {
    // retourne l'entropie due à une partition selon la coordonnee xi
    jeu_donnees_c jeu_v;
    jeu_donnees_c jeu_f;
    partitionne_jdc(jdc, i, &jeu_f, &jeu_v);
    float resultat = 0;

    if (jeu_f.taille > 0) {
        resultat += (1.0 * jeu_f.taille / jdc.taille) * entropie(jeu_f);
    }

    if (jeu_v.taille > 0) {
        resultat += (1.0 * jeu_v.taille / jdc.taille) * entropie(jeu_v);
    }

    free(jeu_f.contenu);
    free(jeu_v.contenu);

    return resultat;
}


// Entrées : jdc : jeu de données classifiées, utilisees : vecteur indiquant les critères déjà utilisés
// Sorties : indice du critère qui minimise l’entropie, ou -1 si tous les critères sont utilisés
int minimiseur_entropie(jeu_donnees_c jdc, bool_vec utilisees) {
    int ind_min = -1;
    float entropie_min = INFINITY;

    for (int i = 0; i < utilisees.dim; i++) {
        if (!utilisees.contenu[i]) {
            float entropie_i = entropie_disjonction_i(jdc, i);
            if (entropie_i < entropie_min) {
                entropie_min = entropie_i;
                ind_min = i;
            }
        }
    }

    return ind_min;
}


// Entrées : jdc : jeu de données classifiées
// Sorties : classe majoritaire du jeu de données
int classe_majoritaire(jeu_donnees_c jdc) {
    int profil[K];
    complete_profil(jdc, profil);
    int classe = 0;
    for (int i = 1; i < K; i++) {
        if (profil[i] > profil[classe]) {
            classe = i;
        }
    }
    return classe;
}


#endif