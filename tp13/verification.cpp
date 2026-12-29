// verification.cpp : contrôle des cas du TP 13
#include "notificateur.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

static_assert(std::is_abstract_v<Notificateur>);
static_assert(std::has_virtual_destructor_v<Notificateur>);
static_assert(!std::is_copy_constructible_v<Notificateur>);  // abstraite : pas de découpage
static_assert(std::is_final_v<NotificateurSMS> && std::is_final_v<NotificateurCourriel>);

namespace {

int echecs = 0;

void verifier(bool condition, const char* nom)
{
    std::cout << (condition ? "[OK]    " : "[ECHEC] ") << nom << '\n';
    if (!condition) {
        ++echecs;
    }
}

template <typename F>
bool refuse(F&& action)
{
    try {
        action();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

/// Exécute `action` en capturant ce qu'elle écrit sur la sortie standard.
template <typename F>
std::string capturer(F&& action)
{
    std::ostringstream tampon;
    auto* ancien = std::cout.rdbuf(tampon.rdbuf());
    action();
    std::cout.rdbuf(ancien);
    return tampon.str();
}

} // namespace

int main()
{
    NotificateurSMS sms;
    NotificateurCourriel courriel;
    // Les compteurs ne bougent qu'après un envoi réussi : on capture la sortie pour ne pas polluer l'écran.
    capturer([&] { sms.envoyer("+22790123456", "bonjour"); });
    verifier(sms.nombreEnvois() == 1, "SMS valide : envoi compté");

    verifier(refuse([&] { sms.envoyer("90123456", "x"); }), "SMS : indicatif manquant refusé");
    verifier(refuse([&] { sms.envoyer("+2279012345", "x"); }), "SMS : numéro trop court refusé");
    verifier(refuse([&] { sms.envoyer("+2279012345A", "x"); }), "SMS : caractère non numérique refusé");
    verifier(refuse([&] { sms.envoyer("+22790123456", ""); }), "message vide refusé");
    verifier(sms.nombreEnvois() == 1, "un refus ne modifie pas le compteur");

    const std::string sorti = capturer([&] { sms.envoyer("+22790123456", std::string(200, 'a')); });
    verifier(sorti.find(std::string(160, 'a')) != std::string::npos
                 && sorti.find(std::string(161, 'a')) == std::string::npos,
             "SMS : message tronqué à 160 caractères");

    capturer([&] { courriel.envoyer("a.moussa@etudiant.uin.ne", "bonjour"); });
    verifier(courriel.nombreEnvois() == 1, "courriel valide : envoi compté");
    for (const char* mauvaise : {"adresse-invalide", "@uin.ne", "moussa@uin", "moussa.uin@ne"}) {
        verifier(refuse([&] { courriel.envoyer(mauvaise, "x"); }),
                 (std::string{"courriel : adresse refusée « "} + mauvaise + " »").c_str());
    }
    verifier(courriel.accuseRecu("a.moussa@etudiant.uin.ne") && !courriel.accuseRecu("autre@uin.ne"),
             "courriel : accusé de réception");

    std::unique_ptr<Notificateur> canal = std::make_unique<NotificateurCourriel>();
    verifier(dynamic_cast<AvecAccuseReception*>(canal.get()) != nullptr, "dynamic_cast : le courriel a un accusé");
    canal = std::make_unique<NotificateurSMS>();
    verifier(dynamic_cast<AvecAccuseReception*>(canal.get()) == nullptr, "dynamic_cast : le SMS n'en a pas");

    std::cout << '\n' << (echecs == 0 ? "Toutes les vérifications passent." : "Des vérifications échouent.") << '\n';
    return echecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
