#pragma once
#include <string>
#include <vector>

namespace uincampus {

struct StatsUE {
    double min = 0;
    double max = 0;
    double moyenne = 0;
    double ecartType = 0;
    int nbAdmis = 0;
    double pourcentageAdmis = 0;
};

int lireEntier(const std::string& invite, int minVal, int maxVal);
double lireNote(const std::string& invite);
std::string mention(double note);
bool estJourCours(int jour);
std::string initiales(const std::string& nomComplet);
StatsUE calculerStats(const std::vector<double>& notes);

}
