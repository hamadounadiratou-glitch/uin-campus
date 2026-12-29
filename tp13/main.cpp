// main.cpp : démonstration du TP 13
#include "notificateur.hpp"

#include <exception>
#include <format>
#include <iostream>
#include <memory>
#include <vector>

int main()
{
    std::vector<std::unique_ptr<Notificateur>> canaux;
    canaux.push_back(std::make_unique<NotificateurSMS>());
    canaux.push_back(std::make_unique<NotificateurCourriel>());

    const auto message = "UIN : les résultats du semestre 1 sont disponibles sur votre espace.";

    const auto tenter = [&](Notificateur& n, std::string_view destinataire) {
        try {
            n.envoyer(destinataire, message);
        } catch (const std::exception& e) {
            std::cerr << std::format("Échec : {}\n", e.what());
        }
    };

    tenter(*canaux[0], "+22790123456");
    tenter(*canaux[0], "90123456");  // indicatif manquant
    tenter(*canaux[1], "a.moussa@etudiant.uin.ne");
    tenter(*canaux[1], "adresse-invalide");

    std::cout << "\nStatistiques :\n";
    for (const auto& n : canaux) {
        std::cout << std::format(" {:<9} {} envoi(s)\n", n->canal(), n->nombreEnvois());
    }

    std::cout << "\nAccusés de réception :\n";
    for (const auto& n : canaux) {
        if (const auto* suivi = dynamic_cast<const AvecAccuseReception*>(n.get())) {
            std::cout << std::format(" {} : reçu = {}\n", n->canal(),
                                     suivi->accuseRecu("a.moussa@etudiant.uin.ne"));
        } else {
            std::cout << std::format(" {} : non pris en charge\n", n->canal());
        }
    }
}
