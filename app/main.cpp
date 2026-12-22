#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <string>
#include <string_view>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

void afficherAide() {
    std::println("Usage : uin-campus [--version|-v] [--aide|-h]");
}

void afficherReleve(const uincampus::Etudiant& etudiant) {
    std::println("{:\n<{}}", "", 72);
    std::println("Relevé de notes - {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:\n<{}}", "", 72);
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}",
                 "Code", "Intitulé", "Coef", "Crédits", "Note", "Statut");
    std::println("{:\n<{}}", "", 72);

    for (const auto& [ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}",
                     ue.code(), ue.intitule(), ue.coefficient(), ue.credits(),
                     note.valeur(), note.estValidante() ? "Validée" : "Non validée");
    }

    std::println("{:\n<{}}", "", 72);
    if (etudiant.aDesResultats()) {
        std::println("Moyenne : {:.2f}    Crédits : {} / {}    Mention : {}",
                     uincampus::arrondir(etudiant.moyenne(), 2),
                     etudiant.creditsObtenus(), etudiant.creditsInscrits(),
                     uincampus::libelle(etudiant.mention()));
    }
}

[[nodiscard]] uincampus::UE saisirUE(int numero) {
    std::println("\nUE {}", numero);
    // Les arguments sont évalués de gauche à droite → questions posées dans l'ordre
    return uincampus::UE{
        uincampus::lireTexteNonVide("  Code : "),
        uincampus::lireTexteNonVide("  Intitulé : "),
        uincampus::lireEntier("  Crédits (1 à 30) : ", 1, 30),
        static_cast<double>(uincampus::lireEntier("  Coefficient (1 à 10) : ", 1, 10))
    };
}

[[nodiscard]] Suite traiterOptions(std::span<char* const> args) {
    for (std::string_view arg : args.subspan(1)) {
        if (arg == "--version" || arg == "-v") {
            std::println("UIN-Campus {}", uincampus::version());
            return Suite::Terminer;
        }
        if (arg == "--aide" || arg == "-h") {
            afficherAide();
            return Suite::Terminer;
        }
        if (!arg.empty() && arg.front() == '-') {
            std::println(stderr, "Option inconnue : {}", arg);
            return Suite::Erreur;
        }
    }
    return Suite::Continuer;
}

} // namespace

int main(int argc, char* argv[]) {
    switch (traiterOptions(std::span{argv, static_cast<std::size_t>(argc)})) {
        case Suite::Terminer: return EXIT_SUCCESS;
        case Suite::Erreur:   return EXIT_FAILURE;
        case Suite::Continuer: break;
    }

    try {
        std::println("UIN-Campus {} – Relevé d'un étudiant\n", uincampus::version());

        const std::string matricule = uincampus::lireTexteNonVide("Matricule : ");
        const std::string nom       = uincampus::lireTexteNonVide("Nom : ");
        const std::string prenom    = uincampus::lireTexteNonVide("Prénom : ");

        uincampus::Etudiant etudiant{matricule, nom, prenom};

        const int nbUE = uincampus::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);

        for (int i = 1; i <= nbUE; ++i) {
            const uincampus::UE ue = saisirUE(i);
            etudiant.enregistrerResultat(ue, uincampus::Note{uincampus::lireNote("  Note : ")});
        }

        afficherReleve(etudiant);

    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
