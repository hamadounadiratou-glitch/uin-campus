#include "uincampus/tp3.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>

namespace uincampus {

int lireEntier(const std::string& invite, int minVal, int maxVal) {
    while (true) {
        std::cout << invite;
        std::string ligne;
        std::getline(std::cin, ligne);
        try {
            int v = std::stoi(ligne);
            if (v >= minVal && v <= maxVal) return v;
        } catch (...) {}
        std::cout << "Valeur invalide. Reessayez entre " << minVal << " et " << maxVal << ".\n";
    }
}

double lireNote(const std::string& invite) {
    while (true) {
        std::cout << invite;
        std::string ligne;
        std::getline(std::cin, ligne);
        for (char& c : ligne) if (c == ',') c = '.';
        try {
            double v = std::stod(ligne);
            if (v >= 0 && v <= 20) return v;
        } catch (...) {}
        std::cout << "Note invalide. Entrez une note entre 0 et 20.\n";
    }
}

std::string mention(double note) {
    if (note < 10) return "Ajourne";
    if (note < 12) return "Passable";
    if (note < 14) return "Assez bien";
    if (note < 16) return "Bien";
    return "Tres bien";
}

bool estJourCours(int jour) {
    return jour >= 1 && jour <= 6;
}

std::string initiales(const std::string& nomComplet) {
    std::stringstream ss(nomComplet);
    std::string mot, res;
    while (ss >> mot) {
        if (!mot.empty()) {
            res += mot[0];
            res += ". ";
        }
    }
    if (!res.empty()) res.pop_back();
    return res;
}

StatsUE calculerStats(const std::vector<double>& notes) {
    StatsUE s;
    if (notes.empty()) return s;
    s.min = *std::min_element(notes.begin(), notes.end());
    s.max = *std::max_element(notes.begin(), notes.end());
    double somme = 0;
    for (double n : notes) somme += n;
    s.moyenne = somme / notes.size();
    double var = 0;
    for (double n : notes) var += (n - s.moyenne) * (n - s.moyenne);
    s.ecartType = std::sqrt(var / notes.size());
    for (double n : notes) if (n >= 10) s.nbAdmis++;
    s.pourcentageAdmis = 100.0 * s.nbAdmis / notes.size();
    return s;
}

}
