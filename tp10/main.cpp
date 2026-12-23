// main.cpp : programme de démonstration du TP 10
#include "examen.hpp"

#include <cstddef>
#include <exception>
#include <format>
#include <iostream>
#include <utility>
#include <vector>

int main()
{
    std::vector<Examen> examens;

    auto tenter = [&examens](std::string code, std::string salle, Examen::Creneau c) {
        try {
            examens.push_back(Examen::planifier(std::move(code), std::move(salle), c));
        } catch (const std::exception& e) {
            std::cout << std::format("Refusé : {}\n", e.what());
        }
    };

    tenter("INF201", "Amphi A", {.jour = 1, .debutMinutes = 8 * 60, .dureeMinutes = 120});
    tenter("INF203", "Amphi A", {.jour = 1, .debutMinutes = 9 * 60, .dureeMinutes = 90});
    tenter("MAT201", "Salle 12", {.jour = 1, .debutMinutes = 9 * 60, .dureeMinutes = 90});
    tenter("PHY201", "Salle 12", {.jour = 7, .debutMinutes = 9 * 60, .dureeMinutes = 90});
    tenter("ANG201", "Salle 12", {.jour = 2, .debutMinutes = 18 * 60, .dureeMinutes = 120});

    std::cout << std::format("Examens planifiés : {}\n", Examen::nombrePlanifies());

    for (std::size_t i{0}; i < examens.size(); ++i) {
        for (std::size_t j{i + 1}; j < examens.size(); ++j) {
            if (seChevauchent(examens[i], examens[j])) {
                std::cout << std::format("Conflit en {} : {} et {}\n", examens[i].salle(),
                                         examens[i].codeUE(), examens[j].codeUE());
            }
        }
    }
}
