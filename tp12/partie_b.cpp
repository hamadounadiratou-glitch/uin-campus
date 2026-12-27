// partie_b.cpp : la composition à la place de l'héritage multiple (TP 12, partie B)
#include <format>
#include <iostream>
#include <optional>
#include <string>
#include <utility>

class Personne {
public:
    explicit Personne(std::string nom) : nom_{std::move(nom)} {}
    [[nodiscard]] const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

/// Contrat de monitorat : quand il existe, l'étudiant est moniteur.
struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)}, matricule_{std::move(matricule)}
    {
    }

    void signerContrat(ContratMonitorat contrat) { monitorat_ = std::move(contrat); }
    void terminerContrat() { monitorat_.reset(); }
    [[nodiscard]] bool estMoniteur() const { return monitorat_.has_value(); }
    [[nodiscard]] const std::optional<ContratMonitorat>& monitorat() const { return monitorat_; }
    [[nodiscard]] const std::string& matricule() const { return matricule_; }

private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;  // « peut avoir » un contrat
};

int main()
{
    Etudiant e{"Garba", "UIN-2026-042"};
    std::cout << std::format("{} est moniteur ? {}\n", e.nom(), e.estMoniteur() ? "oui" : "non");

    e.signerContrat({.indemnite = 45'000, .ueEncadree = "INF201"});
    if (e.estMoniteur()) {
        std::cout << std::format("{} encadre {} pour {} F\n", e.nom(), e.monitorat()->ueEncadree,
                                 e.monitorat()->indemnite);
    }

    e.terminerContrat();
    std::cout << std::format("{} est moniteur ? {}\n", e.nom(), e.estMoniteur() ? "oui" : "non");
}
