#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Evenement {
    long long t;
    std::string type;   // MOUVEMENT ou SIGNE
    std::string genre;
};

std::string risque(const std::string& genre) {
    if (genre == "TETE" || genre == "MARCHE") return "NUL";
    if (genre == "CONSTANTE") return "FAIBLE";
    if (genre == "ACCELERE" || genre == "VERTICAL") return "FORT";
    return "TRES_FORT";  // ROTATION et SUBI
}

int main() {
    long long T;
    int n;
    std::cin >> T >> n;

    std::vector<Evenement> ev(n);
    for (auto& e : ev) {
        std::cin >> e.t >> e.type >> e.genre;
    }

    // Premier signe et arrêt : déterminés d'abord
    long long arret = T;
    int iSigne = -1;
    for (int i = 0; i < n; ++i) {
        if (ev[i].type == "SIGNE") {
            iSigne = i;
            arret = ev[i].t;
            break;
        }
    }

    // Segments et conflit cumulé avant l'arrêt
    long long conflit = 0;
    bool aucun = true;
    for (int i = 0; i < n; ++i) {
        if (ev[i].type != "MOUVEMENT") continue;

        long long fin = T;
        for (int j = i + 1; j < n; ++j) {
            if (ev[j].type == "MOUVEMENT") {
                fin = ev[j].t;
                break;
            }
        }

        const std::string r = risque(ev[i].genre);
        std::cout << "SEGMENT " << ev[i].t << " " << fin << " "
                  << ev[i].genre << " " << r << "\n";
        aucun = false;

        if (r == "FORT" || r == "TRES_FORT") {
            conflit += std::max(0LL, std::min(fin, arret) - ev[i].t);
        }
    }
    if (aucun) std::cout << "SEGMENT AUCUN\n";

    if (iSigne >= 0) {
        std::cout << "PREMIER_SIGNE " << ev[iSigne].t << " "
                  << ev[iSigne].genre << "\n";
    } else {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    }
    std::cout << "ARRET " << arret << "\n";
    std::cout << "CONFLIT " << conflit << "\n";
    std::cout << "DE_TROP " << (T - arret) << "\n";
    return 0;
}