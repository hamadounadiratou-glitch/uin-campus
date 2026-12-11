#pragma once
#include <string>

namespace uincampus {

std::string lireTexte(const std::string& invite);
int lireEntier(const std::string& invite, int minVal, int maxVal);
double lireNote(const std::string& invite);

}
