// verification.cpp : contrôle des opérations de Matrice (à lancer avant de rendre le TP)
#include "matrice.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

int echecs = 0;

void verifier(bool condition, const char* nom)
{
    std::cout << (condition ? "[OK]    " : "[ECHEC] ") << nom << '\n';
    if (!condition) {
        ++echecs;
    }
}

template <typename F>
bool leve(F&& action)
{
    try {
        action();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

} // namespace

int main()
{
    const Matrice a{{1, 2}, {3, 4}};
    const Matrice b{{5, 6}, {7, 8}};

    verifier(a.lignes() == 2 && a.colonnes() == 2 && a(1, 0) == 3.0, "dimensions et accès m(i, j)");
    verifier((a + b) == Matrice{{6, 8}, {10, 12}}, "addition");
    verifier((b - a) == Matrice{{4, 4}, {4, 4}}, "soustraction");
    verifier((a * 2.0) == Matrice{{2, 4}, {6, 8}} && (2.0 * a) == (a * 2.0), "produit par un scalaire, dans les deux sens");
    verifier((a * b) == Matrice{{19, 22}, {43, 50}}, "produit matriciel 2x2");
    verifier((Matrice{{1, 2, 3}} * Matrice{{1}, {2}, {3}}) == Matrice{{14}}, "produit 1x3 par 3x1");
    verifier(Matrice{{1, 2, 3}, {4, 5, 6}}.transposee() == Matrice{{1, 4}, {2, 5}, {3, 6}}, "transposée 2x3");
    verifier(!(Matrice{{1, 2}} == Matrice{{1}, {2}}), "mêmes valeurs, dimensions différentes : pas égales");
    verifier(leve([&] { (void)(a + Matrice{{1, 2, 3}}); }), "addition de dimensions différentes refusée");
    verifier(leve([&] { (void)(Matrice{{1, 2}} * Matrice{{1, 2}}); }), "produit incompatible refusé");
    verifier(leve([] { const Matrice m{{1, 2}, {3}}; (void)m; }), "lignes de longueurs différentes refusées");

    Matrice c = a;
    c += b;
    c *= 0.5;
    verifier(c == Matrice{{3, 4}, {5, 6}}, "+= puis *=");
    Matrice d = std::move(c);
    verifier(d == Matrice{{3, 4}, {5, 6}}, "déplacement (règle du zéro)");

    std::cout << '\n' << (echecs == 0 ? "Toutes les vérifications passent." : "Des vérifications échouent.") << '\n';
    return echecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
