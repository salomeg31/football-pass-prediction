#ifndef ALGO_ARBRES_H
#define ALGO_ARBRES_H

/* ================================================== */
/* IMPORTATIONS */
/* ================================================== */


#include "traitement_arbres_d.h"
#include "../structures/arbres.h"
#include "../structures/jeu_donnees.h"


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


darbre aux_id3(jeu_donnees_c jdc, bool_vec utilisees);
darbre id3(jeu_donnees_c jdc);
float taux_reussite(darbre arb, jeu_donnees_c base, int len_test);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


// Entrées : jdc : jeu de données classifiées à traiter, utilisees : vecteur indiquant les critères déjà utilisés
// Sorties : arbre de décision construit récursivement à partir du jeu de données
darbre aux_id3(jeu_donnees_c jdc, bool_vec utilisees) {
    int c = jdc_est_uniforme(jdc);

    if (c != -1) {
        return cree_feuille(c);
    }
    else {
        int classe_maj = classe_majoritaire(jdc);
        int i_m = minimiseur_entropie(jdc, utilisees);
        if (i_m == -1) {
            return cree_feuille(classe_maj);
        }

        int d = utilisees.dim;
        bool_vec utilisees_faux;
        bool_vec utilisees_vrai;
        utilisees_faux.dim = d;
        utilisees_vrai.dim = d;

        utilisees_faux.contenu = malloc(sizeof(bool) * d);
        utilisees_vrai.contenu = malloc(sizeof(bool) * d);
        assert(utilisees_faux.contenu != NULL);
        assert(utilisees_vrai.contenu != NULL);

        for (int i = 0; i < d; i++) {
            utilisees_faux.contenu[i] = utilisees.contenu[i];
            utilisees_vrai.contenu[i] = utilisees.contenu[i];
        }

        utilisees_faux.contenu[i_m] = true;
        utilisees_vrai.contenu[i_m] = true;
        jeu_donnees_c jdcv;
        jeu_donnees_c jdcf;
        partitionne_jdc(jdc, i_m, &jdcf, &jdcv);
        darbre faux;
        darbre vrai;

        if (jdcf.taille == 0) {
            faux = cree_feuille(classe_maj);
        }
        else {
            faux = aux_id3(jdcf, utilisees_faux);
        }

        if (jdcv.taille == 0) {
            vrai = cree_feuille(classe_maj);
        }
        else {
            vrai = aux_id3(jdcv, utilisees_vrai);
        }

        free(utilisees_faux.contenu);
        free(utilisees_vrai.contenu);
        free(jdcf.contenu);
        free(jdcv.contenu);

        return cree_noeud(i_m, faux, vrai);
    }
}

// Entrées : jdc : jeu de données d’entraînement
// Sorties : arbre de décision construit par l’algorithme ID3
darbre id3(jeu_donnees_c jdc) {
    int d = jdc.contenu[0]->donnee.dim;
    bool_vec util;
    util.dim = d;

    util.contenu = (bool *)malloc(d * sizeof(bool));
    assert(util.contenu != NULL);

    for (int k = 0; k < d; k++) {
        util.contenu[k] = false;
    }

    darbre arbre = aux_id3(jdc, util);
    free(util.contenu);
    return arbre;
}


// Entrées : arb : arbre utilisé pour les prédictions, base : jeu de données de test, len_test : nombre de données à tester
// Sorties : taux de réussite des prédictions
float taux_reussite(darbre arb, jeu_donnees_c base, int len_test) {
    int bons = 0;
    for (int i = 0; i < len_test; i++) {
        int vrai_classe = base.contenu[i]->classe;
        int classe_trouve = lit_darbre(arb, base.contenu[i]->donnee);
        if (vrai_classe == classe_trouve) {
            bons++;
        }
    }
    return 1.0 * bons / len_test;
}


#endif