#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <exception>
#include <cstddef>
#include <format>
#include <memory>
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

/// Affiche le rôle et le nom d'un signataire, quel que soit son type de personne.
void afficherSignataire(std::string_view role, const uincampus::Personne& personne) {
    std::println("{:<26}{}", role, personne.nomComplet());  // attention : type statique Personne
}

void afficherReleve(const uincampus::Etudiant& etudiant, const uincampus::Enseignant& responsable,
                    const uincampus::Administratif& agent) {
    std::println("{:=<72}", "");
    std::println("Relevé de notes - {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:=<72}", "");
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}",
                 "Code", "Intitulé", "Coef", "Crédits", "Note", "Statut");
    std::println("{:-<72}", "");

    for (const auto& [ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}",
                     ue->code(), ue->intitule(), ue->coefficient(), ue->credits(),
                     note, note.estValidante() ? "Validée" : "Non validée");
    }

    std::println("{:-<72}", "");
    if (etudiant.aDesResultats()) {
        const auto& meilleur = etudiant.meilleurResultat();
        std::println("Moyenne : {:.2f}    Crédits : {} / {}    Mention : {}",
                     uincampus::arrondir(etudiant.moyenne(), 2),
                     etudiant.creditsObtenus(), etudiant.creditsInscrits(),
                     etudiant.mention());
        std::println("Meilleur résultat : {} ({:.2f})", meilleur.ue->code(), meilleur.note);
    }
    std::println("{:-<72}", "");
    afficherSignataire("Visa du responsable :", responsable);
    afficherSignataire("Établi par :", agent);
}

[[nodiscard]] uincampus::EtatCivil saisirEtatCivil() {
    return {
        .nom = uincampus::lireTexteNonVide("  Nom : "),
        .prenom = uincampus::lireTexteNonVide("  Prénom : "),
    };
}

[[nodiscard]] uincampus::Grade saisirGrade() {
    std::println("  1. Assistant  2. Maître-assistant  3. Maître de conférences  4. Professeur");
    return static_cast<uincampus::Grade>(uincampus::lireEntier("  Grade (1 à 4) : ", 1, 4) - 1);
}

[[nodiscard]] std::unique_ptr<uincampus::ModeEvaluation> saisirModeEvaluation();  // définie plus bas

[[nodiscard]] uincampus::UE saisirUE(int numero) {
    std::println("\nUE {}", numero);
    std::string code = uincampus::lireTexteNonVide("  Code : ");
    std::string intitule = uincampus::lireTexteNonVide("  Intitulé : ");
    const int credits = uincampus::lireEntier("  Crédits (1 à 30) : ", 1, 30);
    const int coefficient =
        uincampus::lireEntier("  Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);
    auto evaluation = saisirModeEvaluation();  // unique_ptr<ModeEvaluation>
    return uincampus::UE{std::move(code), std::move(intitule), credits,
                         static_cast<double>(coefficient == 0 ? credits : coefficient),
                         std::move(evaluation)};  // unique_ptr -> shared_ptr<const ModeEvaluation>
}

void afficherClassement(const uincampus::Promotion& promotion,
                        const uincampus::Enseignant& responsable) {
    std::println("\n{:=<64}", "");
    std::println("Classement - {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("Responsable : {} ({})", responsable.nomComplet(), responsable.grade());
    std::println("{:=<64}", "");
    for (const auto& [rang, etudiant] : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang, etudiant->nomComplet(),
                     uincampus::arrondir(etudiant->moyenne(), 2),
                     etudiant->mention());
    }
}

[[nodiscard]] uincampus::Matricule saisirMatricule(uincampus::Matricule::Generateur& generateur) {
    while (true) {
        const std::string saisie =
            uincampus::lireTexte("  Matricule (Entrée = attribution automatique) : ");
        if (saisie.empty()) {
            uincampus::Matricule attribue = generateur.suivant();
            std::println("  -> matricule attribué : {}", attribue);
            return attribue;
        }
        if (uincampus::Matricule::estValide(saisie)) {
            return uincampus::Matricule{saisie};
        }
        std::println("  Format attendu : {}-AAAA-NNN (ex. {}-2026-001)",
                     uincampus::Matricule::prefixe, uincampus::Matricule::prefixe);
    }
}

[[nodiscard]] std::unique_ptr<uincampus::ModeEvaluation> saisirModeEvaluation() {
    std::println("  Mode d'évaluation : 1. Examen seul  2. Contrôle continu + examen  3. Moyenne de devoirs");
    switch (uincampus::lireEntier("  Choix (1 à 3) : ", 1, 3)) {
        case 1:
            return std::make_unique<uincampus::ExamenSeul>();
        case 2: {
            const int pourcentage =
                uincampus::lireEntier("  Poids du contrôle continu en % (10 à 90) : ", 10, 90);
            return std::make_unique<uincampus::ControleContinuEtExamen>(pourcentage / 100.0);
        }
        default: {
            const int nombre = uincampus::lireEntier("  Nombre de devoirs (2 à 10) : ", 2, 10);
            return std::make_unique<uincampus::MoyenneDesDevoirs>(nombre);
        }
    }
}

[[nodiscard]] uincampus::Note saisirNoteFinale(const uincampus::UE& ue) {
    const uincampus::ModeEvaluation& evaluation = ue.evaluation();
    std::vector<uincampus::Note> epreuves;
    epreuves.reserve(evaluation.nombreEpreuves());
    for (std::size_t k{0}; k < evaluation.nombreEpreuves(); ++k) {
        epreuves.emplace_back(uincampus::lireNote(
            std::format("     {} - {} : ", ue.code(), evaluation.libelleEpreuve(k))));
    }
    return ue.noteFinale(epreuves);  // loi de Déméter : l'UE délègue à son mode
}

void afficherAnnuaire(std::span<const uincampus::Personne* const> personnes) {
    std::println("\n{:=<64}", "");
    std::println("Annuaire ({} personnes)", personnes.size());
    std::println("{:=<64}", "");
    for (const uincampus::Personne* p : personnes) {
        std::println("{:<26}{}", p->statut(), p->nomComplet());  // liaison dynamique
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

        std::println("\nResponsable pédagogique");
        uincampus::EtatCivil etatCivilResponsable = saisirEtatCivil();
        const uincampus::Grade grade = saisirGrade();
        const uincampus::Enseignant responsable{
            std::move(etatCivilResponsable), grade,
            uincampus::lireTexteNonVide("  Spécialité : ")};

        std::println("\nAgent de scolarité");
        const uincampus::Administratif agent{
            saisirEtatCivil(), "Scolarité", uincampus::lireTexteNonVide("  Fonction : ")};

        // 1. Programme du semestre : les UE sont partagées par le semestre et les résultats
        uincampus::Semestre semestre{uincampus::lireTexteNonVide("Semestre (ex. B2 Informatique - S3) : ")};
        const int nbUE = uincampus::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);
        for (int i{1}; i <= nbUE; ++i) {
            try {
                semestre.ajouterUE(saisirUE(i));
            } catch (const std::invalid_argument& e) {
                std::println(stderr, "  {} - UE ignorée", e.what());
            }
        }
        std::println("\nProgramme - {} ({} crédits)", semestre.libelle(), semestre.totalCredits());
        for (const auto& ue : semestre.ues()) {
            std::println("  {:<8} {:<30} {:>2} cr. {}", ue->code(), ue->intitule(), ue->credits(),
                         ue->evaluation().description());
        }

        // 2. Le générateur de matricules, créé une fois et transmis à la saisie
        const int annee = uincampus::lireEntier("\nAnnée d'inscription (2000 à 2100) : ", 2000, 2100);
        uincampus::Matricule::Generateur generateur{annee};

        // 3. Les étudiants et leurs notes
        const int nbEtudiants = uincampus::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {}", i);
            uincampus::Etudiant etudiant{{
                .matricule = saisirMatricule(generateur),
                .nom       = uincampus::lireTexteNonVide("  Nom : "),
                .prenom    = uincampus::lireTexteNonVide("  Prénom : "),
            }};
            for (const auto& ue : semestre.ues()) {
                etudiant.enregistrerResultat(ue, saisirNoteFinale(*ue));  // l'UE est partagée
            }
            try {
                promotion.inscrire(std::move(etudiant));  // transfert dans la promotion
            } catch (const std::invalid_argument& e) {
                std::println(stderr, "  {} – étudiant ignoré", e.what());
            }
        }

        // 4. Relevés individuels et classement
        for (const uincampus::Etudiant& e : promotion.etudiants()) {
            afficherReleve(e, responsable, agent);
        }
        afficherClassement(promotion, responsable);

        // 5. Annuaire : toutes les personnes, à travers une seule boucle
        std::vector<const uincampus::Personne*> annuaire{&responsable, &agent};
        for (const uincampus::Etudiant& e : promotion.etudiants()) {
            annuaire.push_back(&e);
        }
        afficherAnnuaire(annuaire);

    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
