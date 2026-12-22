#pragma once
#include <string>

namespace uincampus {

std::string lireTexte(const std::string& invite);
int lireEntier(const std::string& invite, int minVal, int maxVal);
double lireNote(const std::string& invite);
/// Lit une ligne non vide (espaces seuls refusés).
std::string lireTexteNonVide(std::string_view invite);
}
