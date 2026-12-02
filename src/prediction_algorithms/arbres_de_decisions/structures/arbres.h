#ifndef ARBRES_H
#define ARBRES_H


/* Type des arbres de décision */
struct darbre_noeud_s
{
    int classe;                  /* la classe ou -1 si nœud interne */
    int i;                       /* la coordonnée de disjonction */
    struct darbre_noeud_s *faux; /* le fils gauche */
    struct darbre_noeud_s *vrai; /* le fils droit */
};
typedef struct darbre_noeud_s *darbre;


#endif