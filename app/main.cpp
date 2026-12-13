#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>
namespace {
enum class Suite { Continuer, Terminer, Erreur };
void afficherAide() {
    std::cout << "Usage : uin-campus [--version] [--aide]\n";
    std::cout << " --version affiche la version et les informations de construction\n";
    std::cout << " --aide affiche cette aide\n";
}
[[nodiscard]] Suite traiterOptions(std::span<char*> arguments) {
    if (arguments.size() <= 1) { return Suite::Continuer; }
    for (const std::string_view option : arguments.subspan(1)) {
        if (option == "--version") {
            std::cout << uincampus::informationsConstruction() << "\n";
            return Suite::Terminer;
        }
        if (option == "--aide") {
            afficherAide();
            return Suite::Terminer;
        }
        std::cout << "Option inconnue : " << option << "\n";
        afficherAide();
        return Suite::Erreur;
    }
    return Suite::Continuer;
}
void afficherLigne(const std::string& libelle, const std::string& valeur) {
    std::cout << std::left << std::setw(24) << libelle << std::right << std::setw(20) << valeur << "\n";
}
std::string fmt2(double v) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << v;
    return oss.str();
}
}
int main(int argc, char* argv[]) {
    const std::span<char*> args{argv, static_cast<std::size_t>(argc)};
    const Suite suite = traiterOptions(args);
    if (suite == Suite::Terminer) { return EXIT_SUCCESS; }
    if (suite == Suite::Erreur) { return EXIT_FAILURE; }
    std::cout << "UIN-Campus " << uincampus::version() << " - Releve d'un etudiant\n\n";
    std::string nom = uincampus::lireTexte("Nom de l'etudiant : ");
    int nbUE = uincampus::lireEntier("Nombre d'UE (1 a 30) : ", 1, 30);
    std::vector<double> notes;
    std::vector<double> coefficients;
    notes.reserve(static_cast<std::size_t>(nbUE));
    coefficients.reserve(static_cast<std::size_t>(nbUE));
    for (int i = 1; i <= nbUE; ++i) {
        notes.push_back(uincampus::lireNote("Note de l'UE " + std::to_string(i) + " : "));
        coefficients.push_back(static_cast<double>(uincampus::lireEntier("Coefficient de l'UE " + std::to_string(i) + " : ", 1, 10)));
    }
    double moyenneGenerale = uincampus::arrondir(uincampus::moyenne(notes, coefficients), 2);
    const auto [mini, maxi, moyenneSimple, ecartType] = uincampus::calculerStatistiques(notes);
    int validees = uincampus::compterValidees(notes, uincampus::seuilValidation);
    std::cout << "\n------------------------------\n";
    afficherLigne("Etudiant", nom);
    afficherLigne("Moyenne ponderee", fmt2(moyenneGenerale));
    afficherLigne("Moyenne simple", fmt2(moyenneSimple));
    afficherLigne("Min / Max", fmt2(mini) + " / " + fmt2(maxi));
    afficherLigne("Ecart-type", fmt2(ecartType));
    afficherLigne("UE validees", std::to_string(validees) + " / " + std::to_string(nbUE));
    afficherLigne("Mention", uincampus::libelle(uincampus::mentionPour(moyenneGenerale)));
    std::cout << "------------------------------\n";
    return EXIT_SUCCESS;
}
