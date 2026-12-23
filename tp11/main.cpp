// main.cpp : moyennes pondérées de 4 étudiants dans 3 UE (TP 11)
#include "matrice.hpp"

#include <iostream>

int main()
{
    const Matrice notes{
        {12.0, 15.0, 9.0},   // étudiant 1
        {14.0, 11.0, 16.0},  // étudiant 2
        {8.0, 10.0, 12.0},   // étudiant 3
        {17.0, 13.5, 15.0},  // étudiant 4
    };
    const Matrice coefficients{{4.0}, {3.0}, {2.0}};  // matrice colonne 3 x 1
    constexpr double sommeCoefficients = 4.0 + 3.0 + 2.0;

    const Matrice moyennes = (notes * coefficients) * (1.0 / sommeCoefficients);

    std::cout << "Notes :\n" << notes << "Moyennes pondérées :\n" << moyennes;
}
