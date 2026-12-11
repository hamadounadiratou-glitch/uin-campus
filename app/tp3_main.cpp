#include "uincampus/tp3.hpp"
#include "uincampus/saisie.hpp"
#include <array>
#include <iomanip>
#include <iostream>

using namespace uincampus;

int main() {
    std::cout << "Nom de l'UE : ";
    std::string ue;
    std::getline(std::cin, ue);

    int nb = lireEntier("Nombre d'etudiants (1 a 200) : ", 1, 200);

    std::vector<double> notes;
    for (int i = 1; i <= nb; ++i) {
        std::string invite = "Note de l'etudiant " + std::to_string(i) + " : ";
        notes.push_back(lireNote(invite));
    }

    StatsUE s = calculerStats(notes);

    std::cout << "\nStatistiques - " << ue << " (" << nb << " etudiants)\n";
    std::cout << "----------------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Note minimale : " << s.min << "\n";
    std::cout << "Note maximale : " << s.max << "\n";
    std::cout << "Moyenne : " << s.moyenne << "\n";
    std::cout << "Ecart-type : " << s.ecartType << "\n";
    std::cout << std::setprecision(1);
    std::cout << "Admis : " << s.nbAdmis << " (" << s.pourcentageAdmis << " %)\n";

    std::cout << "\nRepartition par mention\n";
    std::array<int, 5> repart{};
    for (double n : notes) {
        if (n < 10) repart[0]++;
        else if (n < 12) repart[1]++;
        else if (n < 14) repart[2]++;
        else if (n < 16) repart[3]++;
        else repart[4]++;
    }
    const char* noms[5] = {"Ajourne", "Passable", "Assez bien", "Bien", "Tres bien"};
    for (int i = 0; i < 5; ++i) {
        std::cout << noms[i] << " " << std::string(repart[i], '*') << " (" << repart[i] << ")\n";
    }
    return 0;
}
