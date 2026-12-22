// traceur.hpp : classe qui affiche chaque étape de sa vie (TP 8)
#pragma once

#include <format>
#include <iostream>
#include <string>
#include <utility>

class Traceur {
public:
    explicit Traceur(std::string nom) : nom_{std::move(nom)}
    {
        std::cout << std::format("+ construction de {}\n", nom_);
    }

    // Constructeur de copie : affiché pour pouvoir COMPTER les copies (partie C).
    Traceur(const Traceur& autre) : nom_{autre.nom_}
    {
        std::cout << std::format("# copie de {}\n", nom_);
    }

    ~Traceur() { std::cout << std::format("- destruction de {}\n", nom_); }

private:
    std::string nom_;
};
