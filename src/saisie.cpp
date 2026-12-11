#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"
#include <iostream>
#include <sstream>

namespace uincampus {
namespace {

struct EntierLu { bool valide = false; int valeur = 0; };
struct ReelLu { bool valide = false; double valeur = 0.0; };

std::string lireLigne(const std::string& invite) {
    std::cout << invite;
    std::string ligne;
    std::getline(std::cin, ligne);
    return ligne;
}

[[nodiscard]] EntierLu versEntier(const std::string& texte) {
    std::istringstream flux{texte};
    int valeur = 0;
    char reste = 0;
    bool valide = (flux >> valeur) && !(flux >> reste);
    return {valide, valeur};
}

[[nodiscard]] ReelLu versReel(std::string texte) {
    for (char& c : texte) if (c == ',') c = '.';
    std::istringstream flux{texte};
    double valeur = 0;
    char reste = 0;
    bool valide = (flux >> valeur) && !(flux >> reste);
    return {valide, valeur};
}

}

std::string lireTexte(const std::string& invite) {
    return lireLigne(invite);
}

int lireEntier(const std::string& invite, int minVal, int maxVal) {
    while (std::cin) {
        const auto [valide, valeur] = versEntier(lireLigne(invite));
        if (!valide) {
            std::cout << "  Saisie invalide : entrez un nombre entier.\n";
        } else if (valeur < minVal || valeur > maxVal) {
            std::cout << "  La valeur doit etre entre " << minVal << " et " << maxVal << ".\n";
        } else {
            return valeur;
        }
    }
    return minVal;
}

double lireNote(const std::string& invite) {
    while (std::cin) {
        const auto [valide, note] = versReel(lireLigne(invite));
        if (!valide) {
            std::cout << "  Saisie invalide : entrez un nombre (ex. 12.5 ou 12,5).\n";
        } else if (!estNoteValide(note)) {
            std::cout << "  La note doit etre entre " << noteMin << " et " << noteMax << ".\n";
        } else {
            return note;
        }
    }
    return noteMin;
}

}
