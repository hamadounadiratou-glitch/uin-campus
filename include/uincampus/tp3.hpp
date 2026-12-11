#pragma once
#include <string>
#include <vector>

namespace uincampus {

enum class JourSemaine { Lundi, Mardi, Mercredi, Jeudi, Vendredi, Samedi, Dimanche };

bool estJourDeCours(JourSemaine jour);
std::string nomJour(JourSemaine jour);
std::string initiales(const std::string& nomComplet);
int lireEntier(const std::string& invite, int min, int max);

struct StatsUE {
    double min = 0;
    double max = 0;
    double moyenne = 0;
    double ecartType = 0;
    double pourcentageAdmis = 0;
    int nbAdmis = 0;
    int nbAjournes = 0;
};

StatsUE calculerStats(const std::vector<double>& notes);
std::string mention(double note);

}
