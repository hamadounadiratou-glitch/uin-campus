#include "uincampus/calculs.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace uincampus {

double somme(std::span<const double> valeurs)
{
    return std::accumulate(valeurs.begin(), valeurs.end(), 0.0);
}

double moyenne(std::span<const double> notes)
{
    if (notes.empty()) {
        return 0.0;
    }
    return somme(notes) / static_cast<double>(notes.size());
}

double moyenne(std::span<const double> notes, std::span<const double> coefficients)
{
    if (notes.size() != coefficients.size()) {
        throw std::invalid_argument("notes et coefficients doivent avoir la meme taille");
    }
    double totalPondere = 0.0;
    double totalCoefficients = 0.0;
    for (std::size_t i = 0; i < notes.size(); ++i) {
        totalPondere += notes[i] * coefficients[i];
        totalCoefficients += coefficients[i];
    }
    if (totalCoefficients == 0.0) {
        return 0.0;
    }
    return totalPondere / totalCoefficients;
}

Statistiques calculerStatistiques(std::span<const double> notes)
{
    Statistiques resultat{};
    if (notes.empty()) {
        return resultat;
    }
    const auto [mini, maxi] = std::minmax_element(notes.begin(), notes.end());
    resultat.minimum = *mini;
    resultat.maximum = *maxi;
    resultat.moyenne = moyenne(notes);
    double sommeCarres = 0.0;
    for (const double note : notes) {
        const double ecart = note - resultat.moyenne;
        sommeCarres += ecart * ecart;
    }
    resultat.ecartType = std::sqrt(sommeCarres / static_cast<double>(notes.size()));
    return resultat;
}

int compterValidees(std::span<const double> notes, double seuil)
{
    return static_cast<int>(std::count_if(notes.begin(), notes.end(),
        [seuil](double note) { return note >= seuil; }));
}

double arrondir(double valeur, int decimales)
{
    const double facteur = std::pow(10.0, decimales);
    return std::round(valeur * facteur) / facteur;
}

}
