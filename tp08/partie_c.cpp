// partie_c.cpp : objets dans un std::vector (TP 8, partie C)
// Lancez avec le numéro de la variante : ./partie_c 1   (puis 2, 3, 4)
#include "traceur.hpp"

#include <cstdlib>
#include <vector>

int main(int argc, char* argv[])
{
    const int variante = (argc > 1) ? std::atoi(argv[1]) : 1;
    std::cout << std::format("=== Variante {} ===\n", variante);

    std::vector<Traceur> v;
    switch (variante) {
    case 1:
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
        break;
    case 2:
        v.reserve(3);
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
        break;
    case 3:
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
        break;
    case 4:
        v.reserve(3);
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
        break;
    default:
        std::cout << "Variante inconnue (1 à 4)\n";
        return 1;
    }
    std::cout << "--- fin de main : destruction du vecteur ---\n";
}
