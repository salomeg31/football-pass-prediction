# Football Pass Receiver Prediction

## Project Overview

This project focuses on predicting the receiver of a football pass using machine learning algorithms.

The objective is to study and compare different approaches to pass receiver prediction, starting with a simple statistical baseline and then exploring several machine learning methods.

The project was initially developed as part of a *TIPE* (supervised scientific research project) during preparatory classes in France.

## Algorithms

Several approaches have been implemented:

- **Baseline algorithm:** predicts the most frequent receiver for each passer, based on previously observed passes.
- **k-Nearest Neighbors (k-NN):** predicts the receiver using the similarity between previously observed passer-receiver pairs.
- **Decision Tree:** implements a decision tree algorithm to classify potential pass receivers.
- **CART:** uses the Scikit-learn implementation of Classification and Regression Trees.

The implementations use both C and Python.

## Technologies

| Technology | Usage |
|---|---|
| C | Implementation of k-NN and decision tree algorithms |
| Python | Data preprocessing and machine learning experiments |
| Scikit-learn | CART implementation |
| CSV | Storage and processing of football passing data |
| SQLite | Storage of generated databases |

## Repository Structure

```text
football-pass-prediction/
│
├── [EN] Pass receiver prediction using Machine Learning algorithms.pdf
├── [FR] Prédiction du receveur d'une passe à l'aide d'algorithme d'apprentissages.pdf
│
├── archives/
│   ├── algo_cart_vrai.py
│   └── knn_v2.c
│
├── data/
│   ├── passes.csv
│   └── db_generated/
│       ├── test.csv
│       └── test.db
│
└── src/
    ├── prediction_algorithms/
    │   ├── algo_de_cart.py
    │   ├── algo_de_reference.py
    │   │
    │   ├── algo_knn/
    │   │   ├── constantes_knn.h
    │   │   ├── main_knn.c
    │   │   ├── tests_knn.c
    │   │   ├── fonctions_knn/
    │   │   ├── structures/
    │   │   └── utils/
    │   │
    │   └── arbres_de_decisions/
    │       ├── constantes_arbres.h
    │       ├── main_arbres.c
    │       ├── fonctions_arbres/
    │       ├── structures/
    │       └── utils/
    │
    └── transformation_db/
        ├── base_transformation.py
        └── fonctions_criteres.py
```

## Dataset

The project uses football passing data from the 2014–2015 season, covering 14 matches.

The original dataset is provided in `data/passes.csv`. It is used to generate transformed datasets for the different algorithms.

The dataset originates from the following repository:

- [Jan Van Haaren - MLSA18 Pass Prediction](https://github.com/JanVanHaaren/mlsa18-pass-prediction)

Please refer to the original repository for the dataset's provenance and redistribution conditions.

## Reports

The project includes two reports describing the methodology, algorithm implementations, experimental conditions and results:

- **English report:** `[EN] Pass receiver prediction using Machine Learning algorithms.pdf`
- **French report:** `[FR] Prédiction du receveur d'une passe à l'aide d'algorithme d'apprentissages.pdf`

For a detailed explanation of the methodology and a comparison of the experimental results, please refer to these reports.