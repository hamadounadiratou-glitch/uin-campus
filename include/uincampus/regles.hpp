#pragma once

#include <array>
#include <format>
#include <string>
#include <string_view>

namespace uincampus {

constexpr double noteMin = 0.0;
constexpr double noteMax = 20.0;
constexpr double seuilValidation = 10.0;

enum class Mention { Ajourne, Passable, AssezBien, Bien, TresBien };

struct SeuilMention {
    double seuil;
    Mention mention;
};

constexpr std::array<SeuilMention, 4> seuilsMentions{{
    {10.0, Mention::Passable},
    {12.0, Mention::AssezBien},
    {14.0, Mention::Bien},
    {16.0, Mention::TresBien},
}};

static_assert(seuilsMentions[0].seuil < seuilsMentions[1].seuil);
static_assert(seuilsMentions[1].seuil < seuilsMentions[2].seuil);
static_assert(seuilsMentions[2].seuil < seuilsMentions[3].seuil);
static_assert(seuilsMentions.size() == 4);

[[nodiscard]] bool estNoteValide(double note);
[[nodiscard]] Mention mentionPour(double moyenne);
[[nodiscard]] std::string libelle(Mention m);

}// namaspace uincampus

/// Affichage direct d'une Mention avec std::format / std::println (alignement compris).
template <>
struct std::formatter<uincampus::Mention> : std::formatter<std::string_view> {
    auto format(uincampus::Mention mention, std::format_context& ctx) const
    {
        return std::formatter<std::string_view>::format(uincampus::libelle(mention), ctx);
    }
};
