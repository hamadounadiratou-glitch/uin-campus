// matrice.hpp : matrice de réels (TP 11)
#pragma once

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iosfwd>
#include <vector>

/// Matrice de réels, stockée ligne par ligne dans un vecteur aplati.
/// Invariant : valeurs_.size() == lignes_ * colonnes_.
/// Règle du zéro : copie et déplacement sont générés par std::vector.
class Matrice {
public:
    Matrice(std::size_t lignes, std::size_t colonnes, double valeur = 0.0);

    /// @throws std::invalid_argument si les lignes n'ont pas toutes la même longueur
    Matrice(std::initializer_list<std::initializer_list<double>> lignes);

    [[nodiscard]] std::size_t lignes() const { return lignes_; }
    [[nodiscard]] std::size_t colonnes() const { return colonnes_; }

    double& operator()(std::size_t i, std::size_t j)
    {
        assert(i < lignes_ && j < colonnes_ && "Matrice : indice hors limites");
        return valeurs_[i * colonnes_ + j];
    }
    const double& operator()(std::size_t i, std::size_t j) const
    {
        assert(i < lignes_ && j < colonnes_ && "Matrice : indice hors limites");
        return valeurs_[i * colonnes_ + j];
    }

#if defined(__cpp_multidimensional_subscript)
    double& operator[](std::size_t i, std::size_t j) { return (*this)(i, j); }
    const double& operator[](std::size_t i, std::size_t j) const { return (*this)(i, j); }
#endif

    /// @throws std::invalid_argument si les dimensions diffèrent
    Matrice& operator+=(const Matrice& autre);
    Matrice& operator-=(const Matrice& autre);
    Matrice& operator*=(double k);

    friend Matrice operator+(Matrice a, const Matrice& b) { a += b; return a; }
    friend Matrice operator-(Matrice a, const Matrice& b) { a -= b; return a; }
    friend Matrice operator*(Matrice m, double k) { m *= k; return m; }
    friend Matrice operator*(double k, Matrice m) { m *= k; return m; }

    /// Produit matriciel.
    /// @throws std::invalid_argument si colonnes de a != lignes de b
    friend Matrice operator*(const Matrice& a, const Matrice& b);

    /// Compare les dimensions puis les valeurs.
    friend bool operator==(const Matrice&, const Matrice&) = default;

    [[nodiscard]] Matrice transposee() const;

    friend std::ostream& operator<<(std::ostream& flux, const Matrice& m);

private:
    void verifierMemesDimensions(const Matrice& autre) const;

    std::size_t lignes_;
    std::size_t colonnes_;
    std::vector<double> valeurs_;
};
