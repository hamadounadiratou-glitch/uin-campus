#include "uincampus/regles.hpp"

namespace uincampus {

bool estNoteValide(double note) {
    return note >= noteMin && note <= noteMax;
}

Mention mentionPour(double moyenne) {
    if (moyenne < 10) return Mention::Ajourne;
    if (moyenne < 12) return Mention::Passable;
    if (moyenne < 14) return Mention::AssezBien;
    if (moyenne < 16) return Mention::Bien;
    return Mention::TresBien;
}

std::string libelle(Mention m) {
    switch (m) {
        case Mention::Ajourne: return "Ajourne";
        case Mention::Passable: return "Passable";
        case Mention::AssezBien: return "Assez bien";
        case Mention::Bien: return "Bien";
        case Mention::TresBien: return "Tres bien";
    }
    return "";
}

}
