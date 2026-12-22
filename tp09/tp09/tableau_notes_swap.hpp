// tableau_notes_swap.hpp : version B du TP 9 (copie-et-échange)
#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>

/// Même classe que la version A, mais les deux affectations sont remplacées
/// par un swap ami et un seul opérateur d'affectation par valeur.
class TableauNotes {
public:
    explicit TableauNotes(std::size_t n) : donnees_{new double[n]{}}, taille_{n} {}

    ~TableauNotes() { delete[] donnees_; }

    TableauNotes(const TableauNotes& autre)
        : donnees_{new double[autre.taille_]}, taille_{autre.taille_}
    {
        std::copy(autre.donnees_, autre.donnees_ + taille_, donnees_);
    }

    TableauNotes(TableauNotes&& autre) noexcept
        : donnees_{std::exchange(autre.donnees_, nullptr)}, taille_{std::exchange(autre.taille_, 0)}
    {
    }

    friend void swap(TableauNotes& a, TableauNotes& b) noexcept
    {
        using std::swap;
        swap(a.donnees_, b.donnees_);
        swap(a.taille_, b.taille_);
    }

    // Un seul opérateur : copie OU déplacement selon l'argument.
    TableauNotes& operator=(TableauNotes autre) noexcept
    {
        swap(*this, autre);
        return *this;
    }

    [[nodiscard]] double& operator[](std::size_t i) { return donnees_[i]; }
    [[nodiscard]] const double& operator[](std::size_t i) const { return donnees_[i]; }
    [[nodiscard]] std::size_t taille() const noexcept { return taille_; }

private:
    double* donnees_;
    std::size_t taille_;
};
