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

std::string mention(double note);
bool estJourCours(int jour);
std::string initiales(const std::string& nomComplet);
StatsUE calculerStats(const std::vector<double>& notes);

}
