
""" Programme tipe analyse fréquentielle
    Entrée: base de données avec nom du passeur, du receveur
    Sortie: En prenant un joueur specifique, prendre le joueur vers qui il passe le plus la balle
            Quel pourcentage de réussite pour ce modèle                                             """

import sys
import os
import random

sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from transformation_db.base_transformation import lire_passes, BaseTransformer

#fonction indice max dans une liste
def max(lst):
    ind_max=0
    val_max=lst[0]
    for i in range(len(lst)):
        if lst[i]>val_max:
            val_max=lst[i]
            ind_max=i
    return ind_max

def main():
    passe = lire_passes()
    baseTransformerPasse = BaseTransformer(database=passe, facteurReduction=1)
    baseTransformerPasse.filterDatabaseBy_PassCoeq()
    donnees = baseTransformerPasse.database

    #Decoupe des passes pour avoir une base d'entrainement et une base test 
    len_databaseTrain = int(0.7 * len(donnees))
    database_train = donnees[:len_databaseTrain]
    database_test = donnees[len_databaseTrain:]

    print("Taille base entrainement :", len_databaseTrain)
    print("Taille base test :", len(database_test))

    """ Rescencement des passes : 
    repertoire[k][l] correspond au nombre de passes dont le passeur est le joueur k et le receveur le joueur l
    """
    repertoire = [[0 for i in range(28)] for k in range (28)]

    for i in range(len(database_train)) :
        ind_passeur = int(database_train[i][2])-1
        ind_receveur = int(database_train[i][3])-1
        repertoire [ind_passeur] [ind_receveur] +=1 

    #performance du modele sur l'autre moitie de la liste 
    for k in range(1, 10, 1):
        succes = 0 
        for i in range(len(database_test)//k):
            ind_passeur = int(database_test[i][2])-1
            ind_receveur = int(database_test[i][3])-1
            if max(repertoire[ind_passeur])==ind_receveur:
                succes+=1
        pourcentage = succes / (len(database_test)//k) * 100
        print(round(len(database_test)/k, 0),"données : ",round(pourcentage, 2), "%")


if __name__ == "__main__":
    main()
