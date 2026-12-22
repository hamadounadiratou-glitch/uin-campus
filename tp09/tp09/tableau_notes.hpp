// tableau_notes.hpp : version A du TP 9 (règle des cinq, opérateurs séparés)
#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>

/// Tableau dynamique de notes qui possède sa mémoire (new[] / delete[]).
/// Invariant : donnees_ désigne un tableau de taille_ éléments, ou vaut
/// nullptr avec taille_ == 0 (objet déplacé).
class TableauNotes {
public:
    explicit TableauNotes(std::size_t n) : donnees_{new double[n]{}}, taille_{n} {}

    ~TableauNotes() { delete[] donnees_; }

    // Copie profonde.
    TableauNotes(const TableauNotes& autre)
        : donnees_{new double[autre.taille_]}, taille_{autre.taille_}
    {
        std::copy(autre.donnees_, autre.donnees_ + taille_, donnees_);
    }

    // Déplacement : on vole le tableau, l'objet source devient vide.
    TableauNotes(TableauNotes&& autre) noexcept
        : donnees_{std::exchange(autre.donnees_, nullptr)}, taille_{std::exchange(autre.taille_, 0)}
    {
    }

    // Affectation par copie : on prépare la copie AVANT de libérer l'ancien tableau.
    TableauNotes& operator=(const TableauNotes& autre)
    {
        if (this != &autre) {
            double* nouveau = new double[autre.taille_];
            std::copy(autre.donnees_, autre.donnees_ + autre.taille_, nouveau);
            delete[] donnees_;
            donnees_ = nouveau;
            taille_ = autre.taille_;
        }
        return *this;
    }

    // Affectation par déplacement.
    TableauNotes& operator=(TableauNotes&& autre) noexcept
    {
        if (this != &autre) {
            delete[] donnees_;
            donnees_ = std::exchange(autre.donnees_, nullptr);
            taille_ = std::exchange(autre.taille_, 0);
        }
        return *this;
    }

    [[nodiscard]] double& operator[](std::size_t i) { return donnees_[i]; }
    [[nodiscard]] const double& operator[](std::size_t i) const { return donnees_[i]; }
    [[nodiscard]] std::size_t taille() const noexcept { return taille_; }

private:
    double* donnees_;
    std::size_t taille_;
};
