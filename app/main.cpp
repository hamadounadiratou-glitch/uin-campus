#include <iostream>
#include "uincampus/version.hpp"

int main() {
    std::cout << "=== UIN-Campus ===" << std::endl;
    std::cout << "Universite Islamique du Niger" << std::endl;
    std::cout << "Gestion academique" << std::endl;
    std::cout << "Version : " << uincampus::version() << std::endl;
    std::cout << "Squelette du projet - TP2" << std::endl;
    return 0;
}