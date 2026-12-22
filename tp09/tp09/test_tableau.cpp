// test_tableau.cpp : parties A et B du TP 9
// Version A : g++ ... test_tableau.cpp
// Version B : g++ ... -DTABLEAU_HEADER='"tableau_notes_swap.hpp"' test_tableau.cpp
#ifndef TABLEAU_HEADER
#define TABLEAU_HEADER "tableau_notes.hpp"
#endif
#include TABLEAU_HEADER

#include <cassert>
#include <iostream>
#include <type_traits>
#include <vector>

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);

int main()
{
    TableauNotes a{3};
    a[0] = 12.0;
    a[1] = 15.0;
    a[2] = 9.0;

    TableauNotes b = a;  // constructeur de copie
    b[0] = 20.0;
    assert(a[0] == 12.0);  // copie profonde : a n'est pas modifié
    std::cout << "copie profonde : OK\n";

    TableauNotes c{1};
    c = a;  // affectation par copie
    assert(c.taille() == 3 && c[2] == 9.0);
    std::cout << "affectation par copie : OK\n";

    TableauNotes& refC = c;  // passer par une référence évite l'avertissement d'auto-affectation
    c = refC;                // auto-affectation
    assert(c.taille() == 3 && c[2] == 9.0);
    std::cout << "auto-affectation : OK\n";

    TableauNotes d = std::move(c);  // constructeur de déplacement
    assert(d.taille() == 3 && c.taille() == 0);
    std::cout << "déplacement : OK (la source est vide)\n";

    TableauNotes e{2};
    e = std::move(d);  // affectation par déplacement
    assert(e.taille() == 3 && d.taille() == 0);
    std::cout << "affectation par déplacement : OK\n";

    TableauNotes& refE = e;
    e = std::move(refE);  // auto-affectation par déplacement
    assert(e.taille() == 3 && e[2] == 9.0);
    std::cout << "auto-affectation par déplacement : OK\n";

    std::vector<TableauNotes> v;
    for (int i{0}; i < 100; ++i) {
        v.push_back(TableauNotes{50});  // réallocations multiples
    }
    assert(v.size() == 100 && v[99].taille() == 50);
    std::cout << "vector avec réallocations : OK\n";

    std::cout << "\nTous les tests passent.\n";
}   // destructions, dont celle de c et d (objets déplacés)
