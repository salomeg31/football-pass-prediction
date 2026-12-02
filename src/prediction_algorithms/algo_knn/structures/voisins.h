#ifndef VOISINS_H
#define VOISINS_H


typedef struct s_cellule *voisins;
struct s_cellule
{
    int indice;      /* indice du point dans le jeu de donnée */
    double distance; /* distance au point de recherche */
    voisins next;
};


#endif