// partie_b.cpp : exception pendant la construction (TP 8, partie B)
// Lancez avec un argument pour changer le cas :
//   ./partie_b echec   -> Fragile f{true}   (B.1)
//   ./partie_b ok      -> Fragile f{false}  (B.2)
#include "traceur.hpp"

#include <exception>
#include <stdexcept>
#include <string_view>

class Fragile {
public:
    explicit Fragile( bool echouer) : premier_{"premier"}, second_{"second"}
    {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }
    ~Fragile() { std::cout << " corps du destructeur de Fragile\n"; }

private:
    Traceur premier_;
    Traceur second_;
};

int main(int argc, char* argv[])
{
    const bool echouer = !(argc > 1 && std::string_view{argv[1]} == "ok");
    try {
        Fragile f{echouer};
    } catch (const std::exception& e) {
        std::cout << std::format("exception : {}\n", e.what());
    }
}
