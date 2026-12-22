// partie_a.cpp : objets simples (TP 8, partie A)
#include "traceur.hpp"

#include <memory>

int main()
{
    std::cout << "--- A.1 : objets locaux ---\n";
    {
        Traceur a{"a"};
        {
            Traceur b{"b"};
        }  // b détruit ici
        Traceur c{"c"};
    }  // c puis a détruits ici

    std::cout << "\n--- A.2 : durée de vie prolongée ---\n";
    {
        const Traceur& ref = Traceur{"prolongé"};
        std::cout << "ref est encore vivante\n";
        (void)ref;
    }  // le temporaire est détruit ici, avec ref
    // À essayer : retirez le mot const ci-dessus, puis compilez. Que se passe-t-il ?

    std::cout << "\n--- A.3 : new sans delete (fuite) ---\n";
    // À essayer : décommentez la ligne suivante.
   // Traceur* fuite = new Traceur{"fuite"};  // jamais détruit

    std::cout << "\n--- A.4 : make_unique ---\n";
    {
        auto p = std::make_unique<Traceur>("dynamique");
        std::cout << "p existe dans ce bloc\n";
    }  // la destruction a lieu ici, automatiquement
    std::cout << "après le bloc\n";
}
