#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace uincampus {
namespace {

struct EntierLu {
    bool valide = false;
    int valeur = 0;
};

struct ReelLu {
    bool valide = false;
    double valeur = 0.0;
};

std::string lireLigne(std::string_view invite) {
    std::cout << invite;
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        throw std::runtime_error("Fin d'entree (EOF) detectee lors de la lecture.");
    }
    return ligne;
}

[[nodiscard]] EntierLu versEntier(const std::string& texte) {
    std::istringstream flux(texte);
    int valeur = 0;
    char reste = 0;
    if (!(flux >> valeur)) {
        return {false, 0};
    }
    if (flux >> reste) {
        return {false, 0};
    }
    return {true, valeur};
}

[[nodiscard]] ReelLu versReel(std::string texte) {
    for (char& c : texte) {
        if (c == ',') {
            c = '.';
        }
    }
    std::istringstream flux(texte);
    double valeur = 0.0;
    char reste = 0;
    if (!(flux >> valeur)) {
        return {false, 0.0};
    }
    if (flux >> reste) {
        return {false, 0.0};
    }
    return {true, valeur};
}

} // namespace

std::string lireTexte(const std::string& invite) {
    return lireLigne(invite);
}

int lireEntier(const std::string& invite, int minVal, int maxVal) {
    while (true) {
        const auto [valide, valeur] = versEntier(lireLigne(invite));
        if (!valide) {
            std::cout << "Saisie invalide : entrez un nombre entier.\n";
        } else if (valeur < minVal || valeur > maxVal) {
            std::cout << "La valeur doit etre entre " << minVal << " et " << maxVal << ".\n";
        } else {
            return valeur;
        }
    }
}

double lireNote(const std::string& invite) {
    while (true) {
        const auto [valide, note] = versReel(lireLigne(invite));
        if (!valide) {
            std::cout << "Saisie invalide : entrez un nombre (ex. 12.5 ou 12,5).\n";
        } else if (!estNoteValide(note)) {
            std::cout << "La note doit etre entre " << noteMin << " et " << noteMax << ".\n";
        } else {
            return note;
        }
    }
}

std::string lireTexteNonVide(std::string_view invite) {
    while (true) {
        std::string ligne = lireLigne(invite);
        constexpr std::string_view blancs = " \t\r\n\v\f";
        if (ligne.find_first_not_of(blancs) != std::string::npos) {
            return ligne;
        }
        std::cout << "Ce champ est obligatoire.\n";
    }
}

} // namespace uincampus
