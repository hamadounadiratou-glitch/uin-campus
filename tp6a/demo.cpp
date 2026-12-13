#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include <iostream>
#include <vector>
int main() {
    std::vector<double> notes{12.0, 15.0, 8.0};
    std::vector<double> coefs{2.0, 3.0, 1.0};
    double m = uincampus::moyenne(notes, coefs);
    std::cout << "Moyenne: " << m << "\n";
    std::cout << "Mention: " << uincampus::libelle(uincampus::mentionPour(m)) << "\n";
    std::cout << "Arrondi: " << uincampus::arrondir(m, 2) << "\n";
}
