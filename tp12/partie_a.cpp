// partie_a.cpp : le losange, héritage non virtuel (TP 12, partie A, questions 1 et 2)
#include <format>
#include <iostream>
#include <string>
#include <utility>

class Personne {
public:
    explicit Personne(std::string nom) : nom_{std::move(nom)}
    {
        std::cout << std::format("  Personne({})\n", nom_);
    }
    [[nodiscard]] const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)}, matricule_{std::move(matricule)}
    {
        std::cout << std::format("  Etudiant({})\n", matricule_);
    }
    [[nodiscard]] const std::string& matricule() const { return matricule_; }

private:
    std::string matricule_;
};

class Employe : public Personne {
public:
    Employe(std::string nom, long long indemnite) : Personne{std::move(nom)}, indemnite_{indemnite}
    {
        std::cout << std::format("  Employe({} F)\n", indemnite_);
    }
    [[nodiscard]] long long indemnite() const { return indemnite_; }

private:
    long long indemnite_;
};

class Moniteur : public Etudiant, public Employe {
public:
    Moniteur(const std::string& nom, std::string matricule, long long indemnite, std::string ue)
        : Etudiant{nom, std::move(matricule)}, Employe{nom, indemnite}, ueEncadree_{std::move(ue)}
    {
        std::cout << std::format("  Moniteur({})\n", ueEncadree_);
    }

private:
    std::string ueEncadree_;
};

int main()
{
    Moniteur m{"Garba", "UIN-2026-042", 45'000, "INF201"};
    std::cout << std::format("sizeof(Moniteur) = {}\n", sizeof(Moniteur));
    // std::cout << m.nom() << '\n';   // question 2 : décommentez cette ligne
    (void)m;
}
