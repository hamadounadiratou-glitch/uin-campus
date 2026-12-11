#pragma once
#include <string>
#include <vector>

namespace carnet {

enum class Ordre { Croissant, Decroissant };

struct Statistiques {
    double minimum = 0;
    double maximum = 0;
    double moyenne = 0;
    int nbValidees = 0;
};

int lireEntier(const std::string& invite, int minVal, int maxVal);
double lireNote(const std::string& invite);

// Calculs : aucune entree-sortie
[[nodiscard]] Statistiques calculerStatistiques(const std::vector<double>& notes);
void appliquerBonus(std::vector<double>& notes, double bonus);
void trier(std::vector<double>& notes, Ordre ordre);

// Interface
void afficherNotes(const std::vector<double>& notes);
void ajouter(std::vector<double>& notes);
void modifier(std::vector<double>& notes);
void supprimer(std::vector<double>& notes);
void afficherStatistiques(const std::vector<double>& notes);
[[nodiscard]] int afficherMenu();

}
