# UIN-Campus

Logiciel de gestion academique - Universite Islamique du Niger.
Projet fil rouge de POO en C++ moderne (C++23).

## Outils

- Compilateur : GCC 16.2.0 (MSYS2 UCRT64)
- Systeme de construction : CMake + Ninja
- Editeur : Bloc-notes / VS Code
- Versionning : Git / GitHub

## Construction

```bash
cmake --preset debug
cmake --build --preset debug
## TP3 - Statistiques d'une UE

Programme qui demande :
- le nom de l'UE
- le nombre d'etudiants (1 a 200)
- chaque note entre 0 et 20 (la virgule est acceptee : 12,5)

Il affiche :
- note minimale, maximale, moyenne, ecart-type
- nombre d'admis et pourcentage d'admis
- repartition par mention en histogramme

Lancer TP3 :
cmake --build build
./build/uin-campus-tp3.exe

## TP4 - Carnet de notes en mode menu

Programme avec menu :
1. Ajouter une note
2. Afficher les notes
3. Modifier une note
4. Supprimer une note
5. Trier les notes (croissant / decroissant)
6. Statistiques
7. Appliquer un bonus
0. Quitter

Contraintes respectees :
- tout sauf main dans namespace carnet
- chaque option = une fonction
- calculs sans entree-sortie (calculerStatistiques, appliquerBonus, trier)
- tri et bonus avec lambdas
- statistiques dans une struct + liaison structuree
- fonctions de calcul [[nodiscard]]

Lancer TP4 :
cmake --build build
./build/uin-campus-tp4.exe

## Fil rouge Chapitre 4 - Calculs et moyenne ponderee

- Module calculs : somme, moyenne (surcharge), calculerStatistiques, compterValidees, arrondir
- Module regles : estNoteValide, mentionPour, libelle
- Module saisie : lireTexte, lireEntier, lireNote avec structs EntierLu / ReelLu
- main : --version, moyenne ponderee + moyenne simple, ecart-type, mention

Lancer fil rouge :
./build/uin-campus.exe
