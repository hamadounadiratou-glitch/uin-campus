// main.cpp : démonstration du TP 14
#include "departement.hpp"

#include <iostream>

int main()
{
    auto departement = Departement::creer("Mathématiques-Informatique");
    Filiere& info = departement->ouvrirFiliere("Informatique");
    Filiere& maths = departement->ouvrirFiliere("Mathématiques");

    {
        const auto garba = departement->recruter("Dr Garba");
        const auto issa = departement->recruter("Pr Issa");
        info.designerResponsable(garba);
        maths.designerResponsable(issa);
        std::cout << std::format("Dr Garba est partagé par {} shared_ptr\n", garba.use_count());
    }  // les shared_ptr locaux disparaissent : seul le département possède les enseignants

    departement->afficher();

    std::cout << "\nDr Garba quitte le département :\n";
    departement->seSeparerDe("Dr Garba");
    departement->afficher();
}
