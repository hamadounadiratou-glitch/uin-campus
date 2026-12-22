// mesures.cpp : partie C du TP 9
// Compilez TOUJOURS avec -O2, sinon les mesures n'ont pas de sens.
#ifndef TABLEAU_HEADER
#define TABLEAU_HEADER "tableau_notes.hpp"
#endif
#include TABLEAU_HEADER

#include <chrono>
#include <format>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// Chronomètre RAII du chapitre 8 : affiche la durée à la destruction.
class Chronometre {
public:
    explicit Chronometre(std::string nom)
        : nom_{std::move(nom)}, debut_{std::chrono::steady_clock::now()}
    {
    }

    ~Chronometre()
    {
        const auto duree = std::chrono::steady_clock::now() - debut_;
        const auto us = std::chrono::duration_cast<std::chrono::microseconds>(duree);
        std::cout << std::format("{} : {} µs\n", nom_, us.count());
    }

    Chronometre(const Chronometre&) = delete;
    Chronometre& operator=(const Chronometre&) = delete;

private:
    std::string nom_;
    std::chrono::steady_clock::time_point debut_;
};

int main()
{
    constexpr int nombre = 1'000;
    constexpr std::size_t notes = 10'000;

    {
        Chronometre c{"TableauNotes   : 1000 x 10000 notes, push_back"};
        std::vector<TableauNotes> v;
        for (int i{0}; i < nombre; ++i) {
            v.push_back(TableauNotes{notes});
        }
        std::cout << "  (taille du vecteur : " << v.size() << ")\n";
    }

    {
        Chronometre c{"vector<double>  : 1000 x 10000 notes, push_back"};
        std::vector<std::vector<double>> v;
        for (int i{0}; i < nombre; ++i) {
            v.push_back(std::vector<double>(notes));
        }
        std::cout << "  (taille du vecteur : " << v.size() << ")\n";
    }
}
