// traceur.hpp : Traceur du TP 8, avec constructeur de déplacement (TP 9, partie D)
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

    Traceur(const Traceur& autre) : nom_{autre.nom_}
    {
        std::cout << std::format("# copie de {}\n", nom_);
    }

    // Nouveau : le déplacement. À essayer : retirez noexcept et comparez.
    Traceur(Traceur&& autre) noexcept : nom_{std::move(autre.nom_)}
    {
        autre.nom_ = "(déplacé)";
        std::cout << std::format(" ~ déplacement : {}\n", nom_);
    }

    ~Traceur() { std::cout << std::format("- destruction de {}\n", nom_); }

private:
    std::string nom_;
};
