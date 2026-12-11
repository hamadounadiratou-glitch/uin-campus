#include "uincampus/calculs.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <numeric>

namespace uincampus {

double somme(const std::vector<double>& valeurs) {
    return std::accumulate(valeurs.begin(), valeurs.end(), 0.0);
}

double moyenne(const std::vector<double>& notes) {
    assert(!notes.empty() && "moyenne() : aucune note");
    return somme(notes) / (double)notes.size();
}

double moyenne(const std::vector<double>& notes, const std::vector<double>& coefficients) {
    assert(!notes.empty() && "moyenne() : aucune note");
    assert(notes.size() == coefficients.size() && "moyenne() : tailles differentes");
    double sommeCoef = somme(coefficients);
    assert(sommeCoef > 0 && "moyenne() : somme coefficients nulle");
    double sommePond = std::inner_product(notes.begin(), notes.end(), coefficients.begin(), 0.0);
    return sommePond / sommeCoef;
}

Statistiques calculerStatistiques(const std::vector<double>& notes) {
    assert(!notes.empty() && "calculerStatistiques() : aucune note");
    const auto [mini, maxi] = std::ranges::minmax(notes);
    double moy = moyenne(notes);
    double sommeCarres = std::accumulate(notes.begin(), notes.end(), 0.0,
        [moy](double total, double n) { return total + (n - moy) * (n - moy); });
    return Statistiques{
        .minimum = mini,
        .maximum = maxi,
        .moyenne = moy,
        .ecartType = std::sqrt(sommeCarres / (double)notes.size()),
    };
}

int compterValidees(const std::vector<double>& notes, double seuil) {
    return (int)std::ranges::count_if(notes, [seuil](double n) { return n >= seuil; });
}

double arrondir(double valeur, int decimales) {
    double facteur = std::pow(10.0, decimales);
    return std::round(valeur * facteur) / facteur;
}

}
