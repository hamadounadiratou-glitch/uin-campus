#include "uincampus/tp3.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>

namespace uincampus {

bool estJourDeCours(JourSemaine jour) {
    return jour != JourSemaine::Samedi && jour != JourSemaine::Dimanche;
}

std::string nomJour(JourSemaine jour) {
    switch (jour) {
        case JourSemaine::Lundi: return "Lundi";
        case JourSemaine::Mardi: return "Mardi";
        case JourSemaine::Mercredi: return "Mercredi";
        case JourSemaine::Jeudi: return "Jeudi";
        case JourSemaine::Vendredi: return "Vendredi";
        case JourSemaine::Samedi: return "Samedi";
        case JourSemaine::Dimanche: return "Dimanche";
    }
    return "Inconnu";
}

std::string initiales(const std::string& nomComplet) {
    std::stringstream ss(nomComplet);
    std::string mot, resultat;
    while (ss >> mot) {
        if (!mot.empty()) {
            resultat += mot[0];
            resultat += ". ";
        }
    }
    if (!resultat.empty()) resultat.pop_back();
    return resultat;
}

int lireEntier(const std::string& invite, int min, int max) {
    int valeur = 0;
    while (true) {
        std::cout << invite << " [" << min << "-" << max << "] : ";
        if (std::cin >> valeur && valeur >= min && valeur <= max) {
            return valeur;
        }
        std::cout << "Entree invalide, reessayez.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string mention(double note) {
    if (note >= 16) return "Tres Bien";
    if (note >= 14) return "Bien";
    if (note >= 12) return "Assez Bien";
    if (note >= 10) return "Passable";
    return "Ajourne";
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
    for (double n : notes) {
        if (n >= 10) s.nbAdmis++;
        else s.nbAjournes++;
    }
    s.pourcentageAdmis = 100.0 * s.nbAdmis / notes.size();
    return s;
}

}
