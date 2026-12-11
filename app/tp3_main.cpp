#include "uincampus/tp3.hpp"
#include <iostream>
#include <vector>

using namespace uincampus;

int main() {
    std::cout << "=== TP3 - UIN Campus ===\n";
    std::cout << "1. Jour de cours ?\n";
    std::cout << "2. Initiales d'un nom\n";
    std::cout << "3. Stats d'une UE\n";
    std::cout << "4. Mention d'une note\n";

    int choix = lireEntier("Choix", 1, 4);

    if (choix == 1) {
        std::cout << "\nJours : 1=Lundi 2=Mardi 3=Mercredi 4=Jeudi 5=Vendredi 6=Samedi 7=Dimanche\n";
        int j = lireEntier("Jour", 1, 7);
        JourSemaine jour = static_cast<JourSemaine>(j - 1);
        std::cout << nomJour(jour) << " : ";
        if (estJourDeCours(jour)) std::cout << "Jour de cours\n";
        else std::cout << "Week-end, pas de cours\n";
    }
    else if (choix == 2) {
        std::cout << "Nom complet : ";
        std::cin.ignore();
        std::string nom;
        std::getline(std::cin, nom);
        std::cout << "Initiales : " << initiales(nom) << "\n";
    }
    else if (choix == 3) {
        int n = lireEntier("Nombre de notes", 1, 100);
        std::vector<double> notes;
        for (int i = 0; i < n; i++) {
            std::cout << "Note " << (i + 1) << " : ";
            double v; std::cin >> v;
            notes.push_back(v);
        }
        StatsUE s = calculerStats(notes);
        std::cout << "\nMin : " << s.min << "\n";
        std::cout << "Max : " << s.max << "\n";
        std::cout << "Moyenne : " << s.moyenne << "\n";
        std::cout << "Ecart-type : " << s.ecartType << "\n";
        std::cout << "Admis : " << s.nbAdmis << " (" << s.pourcentageAdmis << "%)\n";
        std::cout << "Ajournes : " << s.nbAjournes << "\n";
    }
    else if (choix == 4) {
        std::cout << "Note : ";
        double note; std::cin >> note;
        std::cout << "Mention : " << mention(note) << "\n";
    }
    return 0;
}
