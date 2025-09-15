#include <iostream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <string>

using namespace std;

#include "Date.h"

// Correction : utiliser le membre d'instance tps, pas Date::tps (qui serait statique)
// De plus, les constructeurs ne doivent pas retourner int, mais être définis comme Date::Date

Date::Date() {
    cout << "Appel du constructeur par défaut" << endl;
    tps = time(NULL);
}

Date::Date(int j, int m, int a) {
    cout << "Appel du constructeur avec paramètres" << endl;
    tps = time(NULL);
    struct tm timeinfo;
    localtime_s(&timeinfo, &tps);
    timeinfo.tm_mday = j;
    timeinfo.tm_mon = m - 1; // Mois en C++ : 0-11
    timeinfo.tm_year = a - 1900; // Année depuis 1900
    timeinfo.tm_hour = 0;
    timeinfo.tm_min = 0;
    timeinfo.tm_sec = 0;
    tps = mktime(&timeinfo);
}

Date::Date(const Date & original): tps(original.tps) {
    cout << "Appel du constructeur de copie" << endl;
}
Date::~Date() {
    cout << "Appel du destructeur" << endl;
}

string Date::format(t_DateFormat format) {
    struct tm timeinfo;
    localtime_s(&timeinfo, &tps);
    ostringstream oss;
    if (format == Numerique) {
        oss << setfill('0') << setw(2) << timeinfo.tm_mday << "/"
            << setfill('0') << setw(2) << (timeinfo.tm_mon + 1) << "/"
            << (timeinfo.tm_year + 1900);
    }
    else if (format == DateCourt) {
        oss << jours[timeinfo.tm_wday] << " "
            << setfill('0') << setw(2) << timeinfo.tm_mday << " "
            << mois[timeinfo.tm_mon] << " "
            << (timeinfo.tm_year + 1900);
    }
    else if (format == DateLong) {
        oss << jours[timeinfo.tm_wday] << " "
            << setfill('0') << setw(2) << timeinfo.tm_mday << " "
            << mois[timeinfo.tm_mon] << " "
            << (timeinfo.tm_year + 1900) << ", "
            << setfill('0') << setw(2) << timeinfo.tm_hour << ":"
            << setfill('0') << setw(2) << timeinfo.tm_min;
    }
    return oss.str();
}
int Date::numJour() {
    struct tm timeinfo;
    localtime_s(&timeinfo, &tps);
    return timeinfo.tm_wday + 1; // tm_wday : 0=dimanche, ..., 6=samedi
}
int Date::nbJours(Date d) {
    return static_cast<int>(difftime(tps, d.tps) / (60 * 60 * 24));
}

const string Date::jours[7] = { "dimanche",
                                "lundi",
                                "mardi",
                                "mercredi",
                                "jeudi",
                                "vendredi",
                                "samedi"
                              };

const string Date::mois[12] = { "janvier",
                                "fevrier",
                                "mars",
                                "avril",
                                "mai",
                                "juin",
                                "juillet",
                                "aout",
                                "septembre",
                                "octobre",
                                "novembre",
                                "décembre"
                              };