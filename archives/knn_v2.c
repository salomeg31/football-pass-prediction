#include <assert.h>
#include <math.h> // Attention à compiler avec l'option -lm
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#define NBCRIT 2
int dim = 2; // nb de criteres (on ne compte pas la classe ni l'id)

struct vector_s
{
  int taille;             /* taille du tableau content */
  unsigned char *content; /* tableau d'éléments de [[0, 255]] */
};
typedef struct vector_s *vector;

struct classified_data_s
{
  vector vector; /* le vecteur */
  int class;     /* sa classe */
};
typedef struct classified_data_s *classified_data;

struct database_s
{
  int size;                        /* taille du jeu de données */
  struct classified_data_s *datas; /* tableau contenant les données classifiées */
};
typedef struct database_s *database;

struct arbre_s
{
  int decoupe;
  struct classified_data_s etiquette;
  struct arbre_s *fils_gauche;
  struct arbre_s *fils_droit;
};
typedef struct arbre_s *arbre;

void print_database(database base, int n);
void print_arb(arbre arb, int profondeur);
void delete_database(database b);
void print_vector(vector v);

vector create_zero_vector(int n)
{
  // creation d'un tableau de 0
  unsigned char *tableau = malloc(sizeof(unsigned char) * n);
  assert(tableau != NULL);
  for (int i = 0; i < n; i++)
  {
    tableau[i] = 0;
  }
  // creation du nouveau vecteur
  vector new = malloc(sizeof(struct vector_s));
  assert(new != NULL);
  new->taille = n;
  new->content = tableau;
  return new;
}

int mediane(int composant, database base, int restants)
{
  // init du tableau à 0
  int *tableau = malloc(sizeof(int) * restants);
  for (int i = 0; i < restants; i++)
  {
    tableau[i] = 0;
  }

  // Calcul du nombre de vecteurs dont la coordonnée composant est inférieure à chaque vecteur
  for (int i = 0; i < restants; i++)
  {
    bool a_mettre = false;
    int vect_i = base->datas[i].vector->content[composant];
    for (int j = 0; j < restants; j++)
    {
      int vect_j = base->datas[j].vector->content[composant];
      if (vect_j < vect_i)
      {
        tableau[i]++;
      }
      else if (vect_i == vect_j)
      {
        if (a_mettre)
        {
          tableau[i]++;
          a_mettre = false;
        }
        else
        {
          a_mettre = true;
        }
      }
    }
    if (tableau[i] == (restants) / 2)
    {
      free(tableau);
      return i;
    }
  }
  free(tableau);
  return (-1);
}

void echange_base(database base, int prem_ind, int deux_ind)
{
  struct classified_data_s temp = base->datas[prem_ind];
  base->datas[prem_ind] = base->datas[deux_ind];
  base->datas[deux_ind] = temp;
}

database creer_base(int n)
{
  database data_vide = malloc(sizeof(struct database_s));
  data_vide->size = n;
  data_vide->datas = malloc(n * sizeof(struct classified_data_s));
  return data_vide;
}

void division_base(database base, database petit_base, database grand_base, int coupe, int restants, int composant)
{
  int ind_petit = 0;
  int ind_grand = 0;
  bool a_mettre = false;
  for (int i = 0; i < restants; i++)
  {
    struct classified_data_s vect = base->datas[i];
    if (vect.vector->content[composant] < coupe)
    {
      petit_base->datas[ind_petit] = vect;
      ind_petit++;
    }
    else if (vect.vector->content[composant] == coupe)
    {
      if (!a_mettre)
      {
        grand_base->datas[ind_grand] = vect;
        ind_grand++;
        a_mettre = true;
      }
      else
      {
        petit_base->datas[ind_petit] = vect;
        ind_petit++;
        a_mettre = false;
      }
    }
    else
    {
      grand_base->datas[ind_grand] = vect;
      ind_grand++;
    }
  }
}

arbre cree_arbre_kd(database base, int restants, int composant)
{
  if (restants == 0)
  {
    return NULL;
  }
  else if (restants == 1)
  {
    arbre arb = malloc(sizeof(struct arbre_s));
    arb->decoupe = composant;
    arb->etiquette = base->datas[0];
    arb->fils_droit = NULL;
    arb->fils_gauche = NULL;
    return arb;
  }
  else
  {
    int vect_median = mediane(composant, base, restants);
    assert(vect_median != (-1));
    int val_median = base->datas[vect_median].vector->content[composant];
    echange_base(base, restants - 1, vect_median);

    // Découpe et division de la base selon la valeur de la médiane
    database arb_d = creer_base((restants - 1) / 2);
    database arb_g = creer_base((restants - 1) / 2 + (restants - 1) % 2);

    division_base(base, arb_g, arb_d, val_median, restants - 1, composant);

    // Création de l'arbre
    arbre arb = malloc(sizeof(struct arbre_s));
    arb->decoupe = composant;
    arb->etiquette = base->datas[(restants - 1)];

    arb->fils_droit = cree_arbre_kd(arb_d, (restants - 1) / 2, (composant + 1) % dim);
    arb->fils_gauche = cree_arbre_kd(arb_g, (restants - 1) / 2 + (restants - 1) % 2, (composant + 1) % dim);

    return arb;
  }
}

double distance(vector v_un, vector v_deux)
{
  double dist_sans_rac = 0;
  for (int i = 0; i < dim; i++)
  {
    double diff = v_un->content[i] - v_deux->content[i];
    dist_sans_rac = dist_sans_rac + diff * diff;
  }
  return sqrt(dist_sans_rac);
}

classified_data data_pp(classified_data d_un, classified_data d_deux, classified_data d_trois, vector point)
{
  classified_data min_data = d_un;
  assert(min_data != NULL);
  double dist_min = distance(d_un->vector, point);
  printf("A\n");
  fflush(stdout);
  if (d_deux != NULL)
  {
    printf("D\n");
    fflush(stdout);
    print_vector(d_deux->vector);
    printf("\n");
    fflush(stdout);
    double dist_deux = distance(d_deux->vector, point);
    printf("E\n");
    fflush(stdout);
    if (dist_deux < dist_min)
    {
      min_data = d_deux;
      dist_min = dist_deux;
    }
  }
  printf("B\n");
  fflush(stdout);
  if (d_trois != NULL)
  {
    double dist_trois = distance(d_trois->vector, point);
    if (dist_trois < dist_min)
    {
      min_data = d_trois;
      dist_min = dist_trois;
    }
  }
  printf("C\n");
  fflush(stdout);
  return min_data;
}

int abs(int a)
{
  if (a >= 0)
  {
    return a;
  }
  else
  {
    return (-a);
  }
}

classified_data recherche_ppv(arbre arb, vector point)
{

  if (arb == NULL)
  {
    printf("Arbre NULL\n");
    fflush(stdout);
    return NULL; // Si l'arbre est NULL, on retourne NULL
  }
  /*
  else if(arb->decoupe == (-1)) {
    // Vérifier si l'étiquette contient un vecteur valide
    if (arb->etiquette.vector == NULL) {
      return NULL;  // Si le vecteur est NULL, retourner NULL
    }
    assert(&(arb->etiquette) != NULL);
    return &(arb->etiquette);  // Si on atteint une feuille, on retourne l'étiquette
  }*/
  else
  {
    int dim_dec = arb->decoupe;
    struct classified_data_s data_dec = arb->etiquette;

    vector vec_dec = data_dec.vector;
    int x_i = point->content[dim_dec];
    int v_i = vec_dec->content[dim_dec];

    // Si le point est à gauche
    if (x_i <= v_i)
    {
      classified_data cg = recherche_ppv(arb->fils_gauche, point);

      if (cg == NULL)
      {
        printf("Je récupère un arbre vide g\n");
        fflush(stdout);
        classified_data cd = recherche_ppv(arb->fils_droit, point);
        classified_data max_vec = data_pp(&data_dec, cg, cd, point);
        assert(max_vec != NULL);
        printf("Je sors\n");
        fflush(stdout);
        printf("Je retourne \n");
        fflush(stdout);
        print_vector(max_vec->vector);
        printf("Done");
        fflush(stdout);
        return max_vec;
      }
      assert(cg != NULL);
      vector vect_cg = cg->vector;
      if ((cg != NULL) && (distance(vect_cg, point) <= abs(x_i - v_i)))
      {
        printf("Branche \n");
        fflush(stdout);
        return cg;
      }
      else
      {
        printf("Branche \n");
        fflush(stdout);
        classified_data cd = recherche_ppv(arb->fils_droit, point);
        classified_data max_vec = data_pp(&data_dec, cg, cd, point);
        assert(max_vec != NULL);
        printf("Je retourne \n");
        fflush(stdout);
        print_vector(max_vec->vector);
        printf("Done");
        fflush(stdout);
        return max_vec;
      }
    }
    // Si le point est à droite
    else
    {
      classified_data cd = recherche_ppv(arb->fils_droit, point);
      if (cd == NULL)
      {
        printf("Je récupère un arbre vide d\n");
        fflush(stdout);
        classified_data cg = recherche_ppv(arb->fils_gauche, point);
        if (cg == NULL)
        {
          printf("Un est null");
          fflush(stdout);
        }
        printf("Je récupère \n");
        fflush(stdout);
        print_vector(cg->vector);
        printf("%d %d", cg->vector->content[0], cg->vector->content[1]);
        printf("Done");
        fflush(stdout);
        printf("Test\n");
        fflush(stdout);

        classified_data max_vec = data_pp(&data_dec, cg, cd, point);
        printf("Testtest\n");
        fflush(stdout);
        assert(max_vec != NULL);
        printf("Je sors\n");
        fflush(stdout);
        return max_vec;
      }
      assert(cd != NULL);
      vector vect_cd = cd->vector;
      if ((cd != NULL) && (distance(vect_cd, point) <= abs(x_i - v_i)))
      {
        printf("Branche \n");
        fflush(stdout);
        return cd;
      }
      else
      {
        classified_data cg = recherche_ppv(arb->fils_gauche, point);
        classified_data max_vec = data_pp(&data_dec, cg, cd, point);
        assert(max_vec != NULL);
        printf("Branche \n");
        fflush(stdout);
        return max_vec;
      }
    }
  }
}

/* ------------------------------ */
/* AFFICHAGE ET LIBERATION ESPACE */
/* ------------------------------ */

void delete_vector(vector v)
{
  free(v->content);
  free(v);
}

void delete_database(database b)
{
  for (int i = 0; i < b->size; i++)
  {
    // libère l'espace des vecteurs contenues dans les données classifiées
    delete_vector(b->datas[i].vector);
  }
  // libère l'espace du tableau datas puis de la base elle-meme
  free(b->datas);
  free(b);
}

void print_vector(vector v)
{
  // traitement du cas du vecteur vide
  if (v->taille == 0)
  {
    printf("() ");
  }
  // traitement des autres cas
  else
  {
    printf("(");
    // affiche les coordonnées sauf la dernière
    for (int i = 0; i < (v->taille) - 1; i++)
    {
      printf("%d, ", v->content[i]);
    }
    // affichage de la dernière coordonnée
    printf("%d) \n", v->content[(v->taille) - 1]);
  }
}

void print_database(database b, int n)
{
  // traitement de la base vide
  if (n == 0)
  {
    printf("{} \n");
  }
  // traitement des autres cas
  else
  {
    printf("{ \n");
    // affiche toutes les données
    for (int i = 0; i < n; i++)
    {
      // donnee a traiter
      struct classified_data_s donnee = b->datas[i];
      // affichage du vecteur
      print_vector(donnee.vector);
      // affichage de la classe
      printf(" -> %d \n", donnee.class);
    }
    printf("}");
  }
}

void free_arb(arbre arb)
{
  if (!(arb == NULL))
  {
    arbre arb_g = arb->fils_gauche;
    arbre arb_d = arb->fils_droit;
    free_arb(arb_d);
    free_arb(arb_g);
    free(arb);
  }
}

void print_arb(arbre arb, int profondeur)
{
  // Vérifier si l'arbre est NULL (cas de base de la récursion)
  if (arb == NULL)
  {
    return;
  }

  // Indentation pour visualiser la profondeur de l'arbre
  for (int i = 0; i < profondeur; i++)
  {
    printf("\t"); // Espaces pour chaque niveau de profondeur
  }

  // Affichage du noeud actuel sous forme de "└──" pour un noeud final ou "├──" pour un noeud intermédiaire
  if (arb->fils_gauche == NULL && arb->fils_droit == NULL)
  {
    printf("- "); // Dernier noeud (pas de sous-arbre)
  }
  else
  {
    printf("- "); // Noeud avec des enfants
  }

  // Affichage de l'information du noeud : le vecteur et le critère de découpe
  printf("decoupe: %d ", arb->decoupe);
  print_vector(arb->etiquette.vector);
  printf("\n");

  // Appel récursif sur les sous-arbres gauche et droit avec une profondeur augmentée
  print_arb(arb->fils_gauche, profondeur + 1);
  print_arb(arb->fils_droit, profondeur + 1);
}

/* ---------------- */
/*      TESTS       */
/* ---------------- */

vector creer_vect_test(int x, int y)
{
  vector vect = create_zero_vector(dim);
  vect->taille = dim;
  vect->content[0] = x;
  vect->content[1] = y;
  return vect;
}

database base_test()
{
  // {(0,4), (0,0), (1,1), (6,3), (5,5)}
  database test = creer_base(5);
  vector v1 = creer_vect_test(0, 4);
  vector v2 = creer_vect_test(0, 0);
  vector v3 = creer_vect_test(1, 1);
  vector v4 = creer_vect_test(6, 3);
  vector v5 = creer_vect_test(5, 5);

  test->datas[0].vector = v1;
  test->datas[0].class = 0;

  test->datas[1].vector = v2;
  test->datas[1].class = 0;

  test->datas[2].vector = v3;
  test->datas[2].class = 0;

  test->datas[3].vector = v4;
  test->datas[3].class = 0;

  test->datas[4].vector = v5;
  test->datas[4].class = 0;

  return test;
}

void test_mediane()
{
  // ca marche
  database test = base_test();
  int med_x = mediane(0, test, 5);
  int med_y = mediane(1, test, 5);
  printf("mediane selon x: %d \n", med_x);
  printf("mediane selon y: %d \n", med_y);
  delete_database(test);
}

void test_echange_base()
{
  // ca marche
  database test = base_test();
  echange_base(test, 1, 4);
  print_database(test, 5);
  delete_database(test);
}

void test_division_base()
{
  // ca marche
  database test = base_test();
  database pb = creer_base(2);
  database gb = creer_base(2);
  echange_base(test, 3, 5);
  print_database(test, 4);
  division_base(test, pb, gb, 3, 4, 1);
  print_database(pb, 2);
  print_database(gb, 2);
  free(pb->datas);
  free(pb);
  free(gb->datas);
  free(gb);
  delete_database(test);
}

void test_data_ppv()
{
  database test = base_test();
  classified_data res = data_pp(&(test->datas[0]), &(test->datas[2]), NULL, test->datas[4].vector);
  print_vector((*res).vector);
}

/* ---------------- */
/*  PROG PRINCIPAL  */
/* ---------------- */

int main()
{
  database test = base_test();
  arbre arb_test = cree_arbre_kd(test, 5, 0);
  // print_database(base_test);
  print_arb(arb_test, 0);
  vector a_classer = creer_vect_test(5, 6);
  print_vector(a_classer);
  classified_data resultat = malloc(sizeof(struct classified_data_s));
  printf("Coucou\n");
  fflush(stdout);
  resultat = recherche_ppv(arb_test, a_classer);
  printf("Coucou\n");
  fflush(stdout);
  // le resultat est null
  printf("Le vecteur le plus proche est : \n");
  assert(resultat->vector != NULL);
  print_vector(resultat->vector);
  printf("Sa classe est: %d \n", resultat->class);
  free_arb(arb_test);
  delete_database(test);
  return 0;
}
