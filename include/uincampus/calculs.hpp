#pragma once
#include "uincampus/regles.hpp"
#include <vector>

namespace uincampus {

struct Statistiques {
    double minimum = 0;
    double maximum = 0;
    double moyenne = 0;
    double ecartType = 0;
};

[[nodiscard]] double somme(const std::vector<double>& valeurs);
[[nodiscard]] double moyenne(const std::vector<double>& notes);
[[nodiscard]] double moyenne(const std::vector<double>& notes, const std::vector<double>& coefficients);
[[nodiscard]] Statistiques calculerStatistiques(const std::vector<double>& notes);
[[nodiscard]] int compterValidees(const std::vector<double>& notes, double seuil = seuilValidation);
[[nodiscard]] double arrondir(double valeur, int decimales = 2);

}
