#pragma once
#include <string>

namespace uincampus {

inline constexpr double noteMin = 0.0;
inline constexpr double noteMax = 20.0;
inline constexpr double seuilValidation = 10.0;

enum class Mention { Ajourne, Passable, AssezBien, Bien, TresBien };

[[nodiscard]] bool estNoteValide(double note);
[[nodiscard]] Mention mentionPour(double moyenne);
[[nodiscard]] std::string libelle(Mention m);

}
