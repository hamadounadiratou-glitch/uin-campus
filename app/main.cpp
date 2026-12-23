#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

void afficherAide() {
    std::println("Usage : uin-campus [--version|-v] [--aide|-h]");
}

void afficherReleve(const uincampus::Etudiant& etudiant) {
    std::println("{:=<72}", "");
    std::println("Relevé de notes - {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:=<72}", "");
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}",
                 "Code", "Intitulé", "Coef", "Crédits", "Note", "Statut");
    std::println("{:-<72}", "");

    for (const auto& [ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}",
                     ue.code(), ue.intitule(), ue.coefficient(), ue.credits(),
                     note.valeur(), note.estValidante() ? "Validée" : "Non validée");
    }

    std::println("{:-<72}", "");
    if (etudiant.aDesResultats()) {
        std::println("Moyenne : {:.2f}    Crédits : {} / {}    Mention : {}",
                     uincampus::arrondir(etudiant.moyenne(), 2),
                     etudiant.creditsObtenus(), etudiant.creditsInscrits(),
                     uincampus::libelle(etudiant.mention()));
    }
}

[[nodiscard]] uincampus::UE saisirUE(int numero) {
    std::println("\nUE {}", numero);
    std::string code = uincampus::lireTexteNonVide("  Code : ");
    std::string intitule = uincampus::lireTexteNonVide("  Intitulé : ");
    const int credits = uincampus::lireEntier("  Crédits (1 à 30) : ", 1, 30);
    const int coefficient =
        uincampus::lireEntier("  Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);
    if (coefficient == 0) {
        return uincampus::UE{std::move(code), std::move(intitule), credits};
    }
    return uincampus::UE{std::move(code), std::move(intitule), credits,
                         static_cast<double>(coefficient)};
}

void afficherClassement(const uincampus::Promotion& promotion) {
    std::println("\n{:=<64}", "");
    std::println("Classement - {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");
    int rang{1};
    for (const uincampus::Etudiant* e : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang++, e->nomComplet(),
                     uincampus::arrondir(e->moyenne(), 2), uincampus::libelle(e->mention()));
    }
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
        std::println("UIN-Campus {} – Saisie d'une promotion\n", uincampus::version());

        uincampus::Promotion promotion{uincampus::lireTexteNonVide("Nom de la promotion : ")};

        // 1. Les UE du semestre, saisies une seule fois
        const int nbUE = uincampus::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
        std::vector<uincampus::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));  // temporaire : déplacé dans le vecteur
        }

        // 2. Les étudiants et leurs notes
        const int nbEtudiants = uincampus::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {}", i);
            uincampus::Etudiant etudiant{{
                .matricule = uincampus::lireTexteNonVide("  Matricule : "),
                .nom       = uincampus::lireTexteNonVide("  Nom : "),
                .prenom    = uincampus::lireTexteNonVide("  Prénom : "),
            }};
            for (const uincampus::UE& ue : ues) {
                const double note = uincampus::lireNote(std::format("     Note en {} : ", ue.code()));
                etudiant.enregistrerResultat(ue, uincampus::Note{note});  // ue nommée : copiée
            }
            try {
                promotion.inscrire(std::move(etudiant));  // transfert dans la promotion
            } catch (const std::invalid_argument& e) {
                std::println(stderr, "  {} – étudiant ignoré", e.what());
            }
        }

        // 3. Relevés individuels et classement
        for (const uincampus::Etudiant& e : promotion.etudiants()) {
            afficherReleve(e);
        }
        afficherClassement(promotion);

    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
