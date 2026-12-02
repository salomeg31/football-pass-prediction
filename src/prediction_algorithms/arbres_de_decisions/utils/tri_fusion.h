#ifndef TRI_FUSION_H
#define TRI_FUSION_H


/* ================================================== */
/* PROTOTYPES */
/* ================================================== */


void decoupe(int *a_decoupe, int *decoupe_un, int *decoupe_deux, int t);
int *fusion(int *tab_un, int *tab_deux, int t);
int *tri_fusion(int *a_trier, int t);
void affiche_tab(int *tab, int t);


/* ================================================== */
/* FONCTIONS */
/* ================================================== */


// Entrées : a_decoupe : tableau à découper, decoupe_un : tableau de la première moitié, decoupe_deux : tableau de la deuxième moitié, t : taille du tableau initial
// Sorties : remplissage des deux tableaux découpés
void decoupe(int *a_decoupe, int *decoupe_un, int *decoupe_deux, int t) {
    int ind_tab = 0;
    for (int i = 0; i < t / 2; i++) {
        // remplissage du premier tableau
        decoupe_un[i] = a_decoupe[ind_tab];
        ind_tab++;
    }
    for (int i = 0; i < (t / 2 + t % 2); i++) {
        // remplissage du deuxieme tableau
        decoupe_deux[i] = a_decoupe[ind_tab];
        ind_tab++;
    }
}


// Entrées : tab_un et tab_deux : tableaux triés à fusionner, t : taille totale des deux tableaux
// Sorties : nouveau tableau contenant les éléments des deux tableaux triés
int *fusion(int *tab_un, int *tab_deux, int t) {
    int ind_un = 0;
    int ind_deux = 0;
    int ind_tab = 0;
    int *tab_trie = malloc(sizeof(int) * t);
    assert(tab_trie != NULL);
    while ((ind_un < t / 2) && (ind_deux < (t / 2 + t % 2))) {
        if (tab_un[ind_un] < tab_deux[ind_deux]) {
            tab_trie[ind_tab] = tab_un[ind_un];
            ind_un++;
        }
        else {
            tab_trie[ind_tab] = tab_deux[ind_deux];
            ind_deux++;
        }
        ind_tab++;
    }
    if (ind_deux < (t / 2 + t % 2)) {
        for (int i = ind_deux; i < (t / 2 + t % 2); i++) {
            tab_trie[ind_tab] = tab_deux[i];
            ind_tab++;
        }
    }
    if (ind_un < (t / 2)) {
        for (int i = ind_un; i < t / 2; i++) {
            tab_trie[ind_tab] = tab_un[i];
            ind_tab++;
        }
    }
    return tab_trie;
}


// Entrées : a_trier : tableau d’entiers à trier, t : taille du tableau
// Sorties : tableau contenant les mêmes éléments triés par ordre croissant
int *tri_fusion(int *a_trier, int t) {
    if ((t == 0) || (t == 1)) {
        // cas de base
        return a_trier;
    }
    else {
        // decoupe
        int *dec_un = malloc(sizeof(int) * t / 2);
        int *dec_deux = malloc(sizeof(int) * (t / 2 + t % 2));
        decoupe(a_trier, dec_un, dec_deux, t);
        // trie des tableaux
        int *dec_un_trie = tri_fusion(dec_un, t / 2);
        int *dec_deux_trie = tri_fusion(dec_deux, t / 2 + t % 2);
        // tableau final trie
        int *tab_trie = fusion(dec_un_trie, dec_deux_trie, t);
        free(dec_un_trie);
        free(dec_deux_trie);
        return tab_trie;
    }
}


// Entrées : tab : tableau à afficher, t : taille du tableau
// Sorties : affichage du tableau dans la console
void affiche_tab(int *tab, int t) {
    if (t == 0) {
        printf("[]\n");
    }
    else {
        printf("[ ");
        for (int i = 0; i < (t - 1); i++) {
            printf("%d ", tab[i]);
        }
        printf("%d ]\n", tab[t - 1]);
    }
}


#endif