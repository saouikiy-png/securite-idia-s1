# Projet de Sécurité des Blockchains : Ateliers 1 & 2

Ce dépôt contient le code source complet développé en C++ (*from scratch*) dans le cadre des modules de sécurité et d'ingénierie des blockchains (Master IDIA). Le projet est divisé en deux ateliers complémentaires : l'implémentation des mécanismes fondamentaux de la blockchain (Atelier 1) et la simulation de menaces avec des mécanismes de défense et d'évaluation statistique (Atelier 2).

---

## 📂 Structure du Projet

```text
securite_idia_s1/
├── blockchain/         # Atelier 1 : Fondations de la Blockchain
│   ├── ex1.cpp         # Arbre de Merkle (SHA-256)
│   ├── ex2.cpp         # Preuve de Travail (Proof of Work - PoW)
│   ├── ex3.cpp         # Preuve d'Enjeu (Proof of Stake - PoS)
│   └── ex4.cpp         # Blockchain complète (PoW/PoS, Intégrité & Falsification)
│
└── blockchain2/        # Atelier 2 : Plateforme d'Attaques, Détection et Métriques
    └── atelier2.cpp    # Simulation d'attaque 51%, mitigation et métriques statistiques

```

---

## 🛠️ Atelier 1 : Fondations & Mécanismes de Base

L'Atelier 1 pose les bases cryptographiques et algorithmiques d'une blockchain :

- **Exercice 1 (Arbre de Merkle) :** Implémentation du hachage SHA-256 et construction d'un arbre de Merkle pour résumer un ensemble de transactions sous une empreinte unique (racine).
- **Exercice 2 (Proof of Work) :** Implémentation du minage de blocs par Preuve de Travail avec gestion dynamique de la difficulté et calcul des nonces.
- **Exercice 3 (Proof of Stake) :** Implémentation d'une sélection pondérée et déterministe des validateurs selon leurs mises (*stakes*).
- **Exercice 4 (Blockchain Complète) :** Assemblage des concepts dans une structure de chaîne de blocs unifiée gérant le double consensus (PoW / PoS), la validation globale de l'intégrité de la chaîne et la détection de la falsification de transactions.

---

## 🛡️ Atelier 2 : Simulation d'Attaques, Détection et Mitigation

L'Atelier 2 étend la blockchain de l'atelier précédent en y intégrant un environnement de test d'attaques et de défense :

1. **Simulation d'Attaque (51% Attack & Double Dépense) :**

- Création d'une fourche (*fork*) secrète par un attaquant disposant de plus de puissance de calcul.
- Remplacement d'une transaction légitime par une transaction de double dépense via la règle de la plus longue chaîne.

2. **Module de Détection et Mitigation :**

- Analyse automatique des anomalies de réorganisation de l'historique.
- Contre-mesure active de défense (*Checkpointing* / rejet de réorganisation) pour sécuriser le réseau protégé.

3. **Évaluation Expérimentale & Métriques Statistiques :**

- Campagne de test automatisée sur **100 scénarios** (simulation de type Monte Carlo).
- Calcul de la matrice de confusion et des métriques clés de performance : **Exactitude (Accuracy)**, **Précision (Precision)**, **Rappel (Recall)** et **Taux de Faux Positifs (FPR)**.

---

## ⚙️ Compilation et Exécution (PowerShell / Linux)

Le projet utilise la bibliothèque cryptographique **OpenSSL** pour les fonctions SHA-256.

### Pour l'Atelier 1 (Exemple avec l'exercice 4) :

```powershell
cd blockchain
g++ ex4.cpp -o ex4.exe -lcrypto
.\ex4.exe

```

### Pour l'Atelier 2 :

```powershell
cd blockchain2
g++ atelier2.cpp -o atelier2.exe -lcrypto
.telier2.exe

```

---

## 📊 Exemple de Résultat (Atelier 2)

```text
===== ATELIER 2 : SIMULATION, DETECTION, MITIGATION & METRIQUES =====

--- SCENARIO A : BLOCKCHAIN ATTAQUEE (SANS DEFENSE) ---
[resultat] Attaque REUSSIE : La transaction de Bob a ete annulee.

--- SCENARIO B : BLOCKCHAIN PROTEGEE (AVEC DETECTION & MITIGATION) ---
[MODULE DE DETECTION] Alerte : Tentative de reorganisation de chaine detectee !
[METRIQUE] Profondeur de reorganisation demandee : 1 bloc(s).
[MITIGATION] Contre-mesure active : Reorganisation bloquee (Depassement du seuil de securite).
[resultat] Attaque BLOQUEE : Le systeme de protection a sauvegarde la transaction de Bob !

===============================================================
             EVALUATION EXPERIMENTALE COMPARATIVE             
===============================================================
Type de Reseau      Succes Attaque      Etat de la Transaction
---------------------------------------------------------------
1. Reference        Non (Normal)        Valide (Alice->Bob)
2. Attaquee         OUI (Succes)        Annulee (Double Spend)
3. Protegee         ECHEC (Bloquee)     Securisee (Alice->Bob)
===============================================================

--- ROULEMENT DE LA CAMPAGNE DE TEST STATISTIQUE (100 scenarios) ---
Vrais Positifs (TP)  : 50
Faux Positifs (FP)   : 0
Vrais Negatifs (TN)  : 50
Faux Negatifs (FN)   : 0

===============================================================
          TABLEAU DES METRIQUES D'EVALUATION (ML / STATS)       
===============================================================
Metrique d'Evaluation         Valeur (%)
---------------------------------------------
Exactitude (Accuracy)         100.00 %
Precision (Precision)         100.00 %
Rappel (Recall)               100.00 %
Taux de Faux Positifs (FPR)   0.00 %
===============================================================

```

---

## 👨‍💻 Auteur

Projet réalisé dans le cadre du cursus en Ingénierie des Données et Intelligence Artificielle (IDIA).