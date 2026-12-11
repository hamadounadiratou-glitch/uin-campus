#include "uincampus/tp4.hpp"
#include <algorithm>
#include <iostream>
#include <sstream>

namespace carnet {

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

Statistiques calculerStatistiques(const std::vector<double>& notes) {
    Statistiques s;
    if (notes.empty()) return s;
    auto [mini, maxi] = std::ranges::minmax(notes);
    double somme = 0;
    int validees = 0;
    for (double n : notes) {
        somme += n;
        if (n >= 10) ++validees;
    }
    s.minimum = mini;
    s.maximum = maxi;
    s.moyenne = somme / notes.size();
    s.nbValidees = validees;
    return s;
}

void appliquerBonus(std::vector<double>& notes, double bonus) {
    std::ranges::for_each(notes, [bonus](double& n) {
        n = std::clamp(n + bonus, 0.0, 20.0);
    });
}

void trier(std::vector<double>& notes, Ordre ordre) {
    if (ordre == Ordre::Croissant) {
        std::ranges::sort(notes);
    } else {
        std::ranges::sort(notes, [](double a, double b) { return a > b; });
    }
}

void afficherNotes(const std::vector<double>& notes) {
    if (notes.empty()) {
        std::cout << "Aucune note.\n";
        return;
    }
    for (std::size_t i = 0; i < notes.size(); ++i) {
        std::cout << i + 1 << ". " << notes[i] << "\n";
    }
}

void ajouter(std::vector<double>& notes) {
    notes.push_back(lireNote("Note a ajouter : "));
}

void modifier(std::vector<double>& notes) {
    if (notes.empty()) {
        std::cout << "Aucune note a modifier.\n";
        return;
    }
    afficherNotes(notes);
    int rang = lireEntier("Numero de la note : ", 1, (int)notes.size());
    notes[rang - 1] = lireNote("Nouvelle valeur : ");
}

void supprimer(std::vector<double>& notes) {
    if (notes.empty()) {
        std::cout << "Aucune note a supprimer.\n";
        return;
    }
    afficherNotes(notes);
    int rang = lireEntier("Numero de la note : ", 1, (int)notes.size());
    notes.erase(notes.begin() + (rang - 1));
}

void afficherStatistiques(const std::vector<double>& notes) {
    if (notes.empty()) {
        std::cout << "Aucune note.\n";
        return;
    }
    const auto [mini, maxi, moyenne, validees] = calculerStatistiques(notes);
    std::cout << "Min " << mini << " | Max " << maxi
              << " | Moyenne " << moyenne
              << " | Validees " << validees << "/" << notes.size() << "\n";
}

int afficherMenu() {
    std::cout << "\n=== Carnet de notes ===\n";
    std::cout << "1. Ajouter une note\n2. Afficher les notes\n3. Modifier une note\n";
    std::cout << "4. Supprimer une note\n5. Trier les notes\n6. Statistiques\n";
    std::cout << "7. Appliquer un bonus\n0. Quitter\n";
    return lireEntier("Votre choix : ", 0, 7);
}

}
