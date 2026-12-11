#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/version.hpp"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

void afficherLigne(const std::string& libelle, const std::string& valeur) {
    std::cout << std::left << std::setw(24) << libelle
              << std::right << std::setw(20) << valeur << "\n";
}

std::string fmt2(double v) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << v;
    return oss.str();
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--version") {
        std::cout << "uin-campus " << uincampus::version() << "\n";
        return EXIT_SUCCESS;
    }

    std::cout << "UIN-Campus " << uincampus::version() << " - Releve d'un etudiant\n\n";

    std::string nom = uincampus::lireTexte("Nom de l'etudiant : ");
    int nbUE = uincampus::lireEntier("Nombre d'UE (1 a 30) : ", 1, 30);

    std::vector<double> notes;
    std::vector<double> coefficients;
    for (int i = 1; i <= nbUE; ++i) {
        notes.push_back(uincampus::lireNote("  Note de l'UE " + std::to_string(i) + " : "));
        coefficients.push_back((double)uincampus::lireEntier("  Coefficient de l'UE " + std::to_string(i) + " : ", 1, 10));
    }

    double moyenneGenerale = uincampus::arrondir(uincampus::moyenne(notes, coefficients));
    const auto [mini, maxi, moyenneSimple, ecartType] = uincampus::calculerStatistiques(notes);
    int validees = uincampus::compterValidees(notes);

    std::cout << "\n--------------------------------------------\n";
    afficherLigne("Etudiant", nom);
    afficherLigne("Moyenne ponderee", fmt2(moyenneGenerale));
    afficherLigne("Moyenne simple", fmt2(moyenneSimple));
    afficherLigne("Note min / max", fmt2(mini) + " / " + fmt2(maxi));
    afficherLigne("Ecart-type", fmt2(ecartType));
    afficherLigne("UE validees", std::to_string(validees) + " / " + std::to_string(nbUE));
    afficherLigne("Mention", uincampus::libelle(uincampus::mentionPour(moyenneGenerale)));
    std::cout << "--------------------------------------------\n";
    return EXIT_SUCCESS;
}
