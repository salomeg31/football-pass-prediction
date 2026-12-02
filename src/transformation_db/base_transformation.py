import os
import sys
import random
import csv
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
from fonctions_criteres import distance_euclidienne, distance_horizontal
import sqlite3 as sql3
from sqlite3 import Error


# paths utiles

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
SOURCE_CSV_PATH = os.path.join(BASE_DIR, "../../data", "passes.csv")
DB_DIR = os.path.join(BASE_DIR, "../../data", "db_generated")
BASE_NAME = "test"
DB_PATH = os.path.join(DB_DIR, BASE_NAME + ".db")
EXPORT_CSV_PATH = os.path.join(DB_DIR, BASE_NAME + ".csv")


#constantes utiles

deb_abs = 4
deb_ord = deb_abs + 28


def lire_passes() -> list :
    with open(SOURCE_CSV_PATH, newline="", encoding="utf-8") as lien:
        data = csv.reader(lien)
        next(data)  # Ignore la ligne d'en-tête
        passe = list(data)
    return passe


class BaseTransformer: 
    def __init__(self, database, facteurReduction): 
        self.database = database
        self.facteurReduction = facteurReduction

    #stockage des passes seulement entre coequipers
    def filterDatabaseBy_PassCoeq (self) -> None :
        l = []
        for k in range(len(self.database)):
            ind_passeur = int(self.database[k][2])-1
            ind_receveur = int(self.database[k][3])-1
            if (ind_passeur < 14 and ind_receveur < 14) or (ind_passeur > 13 and ind_receveur > 13):
                l.append(self.database[k])
        self.database = l

    def getStrCoordonneesFromId(self, idJoueur: int, numPasse: int) :
        indice_x_rec = deb_abs + idJoueur
        indice_y_rec = deb_ord + idJoueur
        x = self.database[numPasse][indice_x_rec]
        y = self.database[numPasse][indice_y_rec]
        return x,y

    def isPlayerOnTheField(self, xJoueurStr, yJoueurStr): 
        return xJoueurStr and xJoueurStr !='' and yJoueurStr and yJoueurStr!=''

    def creerPaires(self) -> list[list] :
        nbPasses = len(self.database) // self.facteurReduction #nombre de passes dont l'on va distinguer les paires
        print("taille des donnees: ", nbPasses)

        paires = []
        cpt = 0

        for numPasse in range(nbPasses) :

            idPasseur = int(self.database[numPasse][2])-1
            idReceveur = int(self.database[numPasse][3])-1

            #coordonnees
            xPasseurStr, yPasseurStr = self.getStrCoordonneesFromId(idPasseur, numPasse)
            xReceveurStr, yReceveurStr = self.getStrCoordonneesFromId(idReceveur, numPasse)

            if not (self.isPlayerOnTheField(xPasseurStr, yPasseurStr) and self.isPlayerOnTheField(xReceveurStr, yReceveurStr)):
                continue

            xPasseur, yPasseur = float(xPasseurStr), float(yPasseurStr)
            xReceveur, yReceveur = float(xReceveurStr), float(yReceveurStr)

            #recherche dans quelle equipe est le joueur pour iterer sur les bons coequipiers
            if idPasseur < 14:
                debut_equipe, fin_equipe = 0, 14
            else:
                debut_equipe, fin_equipe = 14, 28

            #choisis un coequiper aleatoire sur le terrain
            coequipiers_valides = []
            for idCoeq in range(debut_equipe, fin_equipe):
                if idCoeq == idPasseur or idCoeq == idReceveur:
                    continue
                xStr, yStr = self.getStrCoordonneesFromId(idCoeq, numPasse)
                if self.isPlayerOnTheField(xStr, yStr):
                    coequipiers_valides.append((idCoeq, xStr, yStr))
            if not coequipiers_valides:
                continue
            idCoeq, xCoeqStr, yCoeqStr = random.choice(coequipiers_valides)

            xCoeq, yCoeq = float(xCoeqStr), float(yCoeqStr)

            #ajout des criteres pour un coequipier aleatoire
            paires.append([
                cpt,
                distance_euclidienne(xPasseur, yPasseur, xCoeq, yCoeq),
                distance_horizontal(xPasseur, xCoeq),
                0
            ])

            cpt +=1 

            #ajout des criteres pour le receveu
            paires.append([
                cpt,
                distance_euclidienne(xPasseur, yPasseur, xReceveur, yReceveur),
                distance_horizontal(xPasseur, xReceveur),
                1
            ])

            cpt +=1

        return paires


def creation_base(nouvelleBase):
    # Creation d'une base vide au bon format (.db)
    # connexion : canal pour accéder à la base depuis python
    os.makedirs(DB_DIR, exist_ok=True)
    connexion = None
    try :
        connexion = sql3.connect(DB_PATH)
        #print (sql3.version)
        # version 2.6.0
    except Error as e:
        print (e)
        return

    # Création d'un curseur dans la base test.db
    # par l'intermédiaire de la connexion établie
    # avec le connect
    curseur = connexion.cursor()

    # Création des champs de la table :
    # Requête SQL qui sera exécutée à la position du curseur
    curseur.execute("""
        CREATE TABLE IF NOT EXISTS donnees (
            Id INTEGER PRIMARY KEY,
            dist_eucl REAL,
            dist_avant REAL,
            receveur BOOL
        )
    """)

    # On vide la table pour éviter les doublons si on relance le script
    curseur.execute("DELETE FROM donnees")

    # Insertion des éléments dans la base
    # Création d'une liste des éléments à insérer au préalable pour pouvoir automatiser
    # Attention aux chaînes de caractères !
    liste = nouvelleBase

    for i in range (len(liste)):
        a = str(liste[i][0])
        b = str(liste[i][1])
        c = str(liste[i][2])
        d = str(liste[i][3])
        chaine = "INSERT INTO donnees (Id , dist_eucl , dist_avant , receveur ) VALUES ("+a+","+b+","+c+","+d+")"
        #print (chaine)
        curseur.execute(chaine)

    # Validation des modifications
    connexion.commit()

    connexion.close()


def export_db_to_csv():
    connexion = sql3.connect(DB_PATH)
    curseur = connexion.cursor()
    curseur.execute("SELECT Id, dist_eucl, dist_avant, receveur FROM donnees")
    lignes = curseur.fetchall()

    with open(EXPORT_CSV_PATH, "w", newline="", encoding="utf-8") as fichier_csv:
        writer = csv.writer(fichier_csv)
        writer.writerow(["Id", "dist_eucl", "dist_avant", "receveur"])
        writer.writerows(lignes)

    connexion.close()


def main():
    passes = lire_passes()
    print(len(passes))
    baseTransformerPasse = BaseTransformer(database=passes, facteurReduction=2)
    baseTransformerPasse.filterDatabaseBy_PassCoeq()
    nouvelleBase = baseTransformerPasse.creerPaires()

    print("Taille de la base des paires : ", len(nouvelleBase))

    creation_base(nouvelleBase)
    export_db_to_csv()


if __name__ == "__main__":
    main()