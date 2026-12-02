#-------------------------------------------------
# IMPORTATION DES BIBLIOTHEQUES
#-------------------------------------------------


import pandas as pd
from sklearn import tree
from sklearn.model_selection import train_test_split 
import os


#-------------------------------------------------
# RECUPERATION DES DONNEES
#-------------------------------------------------


BASE_DIR = os.path.dirname(os.path.abspath(__file__))
DATA_PATH = os.path.join(BASE_DIR, "../..", "data", "db_generated", "test.csv")

data = pd.read_csv(DATA_PATH)

#retire la colonne id inutile
data = data.drop(columns=['Id'])

x = data.drop('receveur', axis= 1) #base de donnees, retire la colonne des classes
y = data['receveur'] #classes associees aux donnees

#division des donnees 
X_train, X_test, y_train, y_test = train_test_split(x, y, train_size=0.7, random_state=0) 

# Apprentissage de l'arbre
arbre = tree.DecisionTreeClassifier()
arbre.fit(X_train,y_train)

#affichage du score
score = arbre.score(X_test, y_test)
print("Le score de ce modèle est", score)

# Visualisation du modèle d'arbre de décision

#export_graphviz(arbre, out_file='arbre.dot', feature_names=x.columns, class_names=['False', 'True'], filled = True)

#conversion du fichier dot en pdf grace a un terminal
"""
%%bash 
dot -Tpdf arbre.dot -o arbre.pdf 
"""