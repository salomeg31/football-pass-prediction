"""arbres de decisions"""

#creation de la struct arbre

class Noeud:
    def __init__(self, i, classe):
        self.i = i # identifiant du noeud
        self.classe = classe #classe du noeud
        self.faux = None  # Pointeur vers l'enfant gauche
        self.vrai = None  # Pointeur vers l'enfant droit

    def est_feuille(self):
        return self.classe != (-1)

    def lit_darbre(self, bool_vec):
        if(est_feuille(self)):
            return self.classe
        else:
            if(bool_vec[self.i]):
                self.lit_darbre_rec(self.vrai,bool_vec)
            else: 
                self.lit_darbre_rec(self.faux,bool_vec)
    
    def lit_darbre_rec(self)

class Abr:
    def __init__(self):
        self.racine = None  # L'arbre commence sans racine

    def inserer(self, a_inserer, classe):
        """Insérer un nœud dans l'arbre binaire"""
        if not self.racine:
            self.racine = Noeud(a_inserer,classe)  # Si l'arbre est vide, le premier nœud devient la racine
        else:
            self.insere_rec(self.racine, a_inserer, classe)

    def insere_rec(self, noeud, a_inserer, classe):
        """Insérer récursivement un nœud dans l'arbre binaire"""
        if a_inserer < noeud.i:
            # Si la valeur est plus petite, elle va à gauche
            if noeud.gauche is None:
                noeud.gauche = Noeud(a_inserer,classe)
            else:
                self.insere_rec(noeud.gauche, a_inserer,classe)
        else:
            # Si la valeur est plus grande ou égale, elle va à droite
            if noeud.droit is None:
                noeud.droit = Noeud(a_inserer,classe)
            else:
                self.insere_rec(noeud.droit, a_inserer,classe)
    