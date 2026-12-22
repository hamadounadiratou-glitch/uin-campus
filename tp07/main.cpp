// main.cpp : programme de démonstration du TP 7
#include "carte_campus.hpp"

#include <exception>
#include <format>
#include <iostream>

int main()
{
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};
        carte.recharger(5'000);

        if (!carte.payer(1'500, "Cafétéria")) {
            std::cout << "Paiement refusé\n";
        }
        if (!carte.payer(4'000, "Reprographie")) {
            std::cout << std::format("Paiement de 4 000 F refusé : solde insuffisant ({} F)\n",
                                     carte.solde());
        }

        std::cout << std::format("\nHistorique de la carte {} :\n", carte.numero());
        for (const auto& [type, montant, libelle, soldeApres] : carte.historique()) {
            const std::int64_t signe = (type == TypeOperation::Recharge) ? montant : -montant;
            std::cout << std::format("{:<10} {:>+8} F   solde {:>7} F\n", libelle, signe,
                                     soldeApres);
        }

        carte.bloquer();
        carte.recharger(1'000);  // lève std::logic_error
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
}
