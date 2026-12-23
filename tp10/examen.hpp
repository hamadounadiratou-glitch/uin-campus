// examen.hpp : une épreuve planifiée (TP 10)
#pragma once

#include <string>

/// Épreuve planifiée : code d'UE, salle et créneau.
/// Invariant : un Examen n'existe que s'il a été créé par planifier(), donc
/// code et salle non vides, jour de 1 à 6, début entre 7 h et 17 h,
/// durée entre 30 min et 4 h, fin au plus tard à 19 h.
class Examen {
public:
    /// Créneau horaire (agrégat, type imbriqué public).
    struct Creneau {
        int jour;           // 1 = lundi … 6 = samedi
        int debutMinutes;   // minutes depuis minuit
        int dureeMinutes;

        [[nodiscard]] constexpr int fin() const { return debutMinutes + dureeMinutes; }
    };

    /// Constructeur nommé : seul moyen de créer un examen.
    /// @throws std::invalid_argument si les données sont invalides
    [[nodiscard]] static Examen planifier(std::string codeUE, std::string salle, Creneau creneau);

    /// Nombre d'examens planifiés avec succès depuis le lancement du programme.
    [[nodiscard]] static int nombrePlanifies() { return nombrePlanifies_; }

    [[nodiscard]] const std::string& codeUE() const { return codeUE_; }
    [[nodiscard]] const std::string& salle() const { return salle_; }
    [[nodiscard]] const Creneau& creneau() const { return creneau_; }

    /// Ami caché : deux examens occupent-ils la même salle au même moment ?
    friend bool seChevauchent(const Examen& a, const Examen& b)
    {
        return a.salle_ == b.salle_
            && a.creneau_.jour == b.creneau_.jour
            && a.creneau_.debutMinutes < b.creneau_.fin()
            && b.creneau_.debutMinutes < a.creneau_.fin();
    }

private:
    Examen(std::string codeUE, std::string salle, Creneau creneau);

    inline static int nombrePlanifies_{0};  // état statique modifiable : à justifier (question 3)

    std::string codeUE_;
    std::string salle_;
    Creneau creneau_;
};
