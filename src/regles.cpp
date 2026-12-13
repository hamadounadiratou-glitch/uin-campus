#include "uincampus/regles.hpp"

namespace uincampus {

bool estNoteValide(double note)
{
    return note >= noteMin && note <= noteMax;
}

Mention mentionPour(double moyenne)
{
    Mention resultat{Mention::Ajourne};
    for (const SeuilMention& s : seuilsMentions) {
        if (moyenne >= s.seuil) {
            resultat = s.mention;
        }
    }
    return resultat;
}

std::string libelle(Mention m)
{
    switch (m) {
        case Mention::Ajourne: return "Ajourne";
        case Mention::Passable: return "Passable";
        case Mention::AssezBien: return "Assez bien";
        case Mention::Bien: return "Bien";
        case Mention::TresBien: return "Tres bien";
    }
    return "Ajourne";
}

}
