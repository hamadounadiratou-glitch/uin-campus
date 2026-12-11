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
