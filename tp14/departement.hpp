// departement.hpp : département, filières et enseignants (TP 14)
#pragma once

#include <algorithm>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

/// Enseignant : son départ est visible (le destructeur s'affiche).
class Enseignant {
public:
    explicit Enseignant(std::string nom) : nom_{std::move(nom)} {}
    ~Enseignant() { std::cout << std::format("  (départ de {})\n", nom_); }

    [[nodiscard]] const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

class Departement;

/// Filière : connaît son département (lien montant) et son responsable (association).
/// Les deux liens sont des weak_ptr : la filière observe, elle ne possède pas.
class Filiere {
public:
    Filiere(std::string nom, std::weak_ptr<const Departement> departement)
        : nom_{std::move(nom)}, departement_{std::move(departement)}
    {
    }

    void designerResponsable(std::weak_ptr<const Enseignant> responsable)
    {
        responsable_ = std::move(responsable);
    }

    [[nodiscard]] inline std::string description() const;  // définie après Departement

private:
    std::string nom_;
    std::weak_ptr<const Departement> departement_;   // lien montant : observe le parent
    std::weak_ptr<const Enseignant> responsable_;    // association : observe l'enseignant
};

/// Département : possède ses enseignants (partageables) et ses filières (composition).
/// Invariant : un département est toujours géré par un shared_ptr (voir creer()).
class Departement : public std::enable_shared_from_this<Departement> {
public:
    /// Seule manière de créer un département : il est toujours géré par un shared_ptr.
    [[nodiscard]] static std::shared_ptr<Departement> creer(std::string nom)
    {
        // make_shared ne peut pas appeler un constructeur privé : new, une seule fois, ici.
        return std::shared_ptr<Departement>(new Departement{std::move(nom)});
    }

    [[nodiscard]] const std::string& nom() const { return nom_; }
    [[nodiscard]] std::size_t nombreEnseignants() const { return enseignants_.size(); }

    std::shared_ptr<const Enseignant> recruter(std::string nom)
    {
        auto e = std::make_shared<const Enseignant>(std::move(nom));
        enseignants_.push_back(e);
        return e;
    }

    void seSeparerDe(const std::string& nom)
    {
        std::erase_if(enseignants_, [&nom](const auto& e) { return e->nom() == nom; });
    }

    Filiere& ouvrirFiliere(std::string nom)
    {
        filieres_.push_back(std::make_unique<Filiere>(std::move(nom), weak_from_this()));
        return *filieres_.back();
    }

    void afficher() const
    {
        std::cout << std::format("Département {} : {} enseignant(s)\n", nom_, enseignants_.size());
        for (const auto& f : filieres_) {
            std::cout << std::format("  {}\n", f->description());
        }
    }

private:
    explicit Departement(std::string nom) : nom_{std::move(nom)} {}

    std::string nom_;
    std::vector<std::shared_ptr<const Enseignant>> enseignants_;  // possède (partageable)
    std::vector<std::unique_ptr<Filiere>> filieres_;              // composition
};

inline std::string Filiere::description() const
{
    const auto departement = departement_.lock();
    const auto responsable = responsable_.lock();
    return std::format("Filière {} ({}) — responsable : {}", nom_,
                       departement ? departement->nom() : "sans département",
                       responsable ? responsable->nom() : "poste vacant");
}
