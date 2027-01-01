// verification.cpp : contrôle des cas du TP 14
#include "departement.hpp"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <type_traits>

namespace {

int echecs = 0;

void verifier(bool condition, const char* nom)
{
    std::cout << (condition ? "[OK]    " : "[ECHEC] ") << nom << '\n';
    if (!condition) {
        ++echecs;
    }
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
    static_assert(!std::is_constructible_v<Departement, std::string>);  // constructeur privé

    auto departement = Departement::creer("Mathématiques-Informatique");
    Filiere& info = departement->ouvrirFiliere("Informatique");
    verifier(info.description().find("poste vacant") != std::string::npos,
             "filière sans responsable désigné : poste vacant");
    verifier(info.description().find("Mathématiques-Informatique") != std::string::npos,
             "la filière connaît son département (weak_from_this)");

    // Question 1 : les références restent valides quand on ouvre d'autres filières.
    for (int i = 0; i < 100; ++i) {
        (void)departement->ouvrirFiliere("F" + std::to_string(i));
    }
    verifier(info.description().find("Informatique") != std::string::npos,
             "la référence vers une filière reste valide après 100 ouvertures (unique_ptr)");

    // Question 3 : un enseignant partagé n'est pas détruit tant qu'un propriétaire le garde.
    auto garba = departement->recruter("Dr Garba");
    info.designerResponsable(garba);
    verifier(garba.use_count() == 2, "enseignant partagé par 2 shared_ptr (département et variable locale)");
    verifier(info.description().find("Dr Garba") != std::string::npos, "responsable affiché");

    const std::string sortie = capturer([&] { departement->seSeparerDe("Dr Garba"); });
    verifier(sortie.empty() && departement->nombreEnseignants() == 0,
             "séparation : pas de destruction tant que la variable locale existe");
    verifier(info.description().find("Dr Garba") != std::string::npos,
             "le responsable reste observable tant qu'il est vivant");

    const std::string depart = capturer([&] { garba.reset(); });
    verifier(depart.find("départ de Dr Garba") != std::string::npos,
             "le dernier propriétaire libéré : l'enseignant est détruit");
    verifier(info.description().find("poste vacant") != std::string::npos,
             "après le départ : poste vacant, sans prévenir la filière");

    std::cout << '\n' << (echecs == 0 ? "Toutes les vérifications passent." : "Des vérifications échouent.") << '\n';
    return echecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
