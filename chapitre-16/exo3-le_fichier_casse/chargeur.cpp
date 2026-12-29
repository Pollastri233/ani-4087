#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static std::vector<std::string> decouper(const std::string& ligne) {
    std::istringstream flux(ligne);
    std::vector<std::string> mots;
    std::string mot;
    while (flux >> mot) {
        mots.push_back(mot);
    }
    return mots;
}

static bool lireEntierPositif(const std::string& mot, long long& valeur) {
    if (mot.empty() || mot.size() > 18 ||
        mot.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    valeur = std::strtoll(mot.c_str(), nullptr, 10);
    return valeur > 0;
}

static bool lireNombre(const std::string& mot, float& valeur) {
    char* fin = nullptr;
    valeur = std::strtof(mot.c_str(), &fin);
    return fin != mot.c_str() && *fin == '\0' && std::isfinite(valeur);
}

static int refuser(const char* raison) {
    std::printf("%s\nLIEU_PRECEDENT_GARDE\n", raison);
    return 0;
}

int main() {
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        return refuser("REFUS ENTETE");
    }

    const std::vector<std::string> entete = decouper(ligne);
    long long prochain = 0;
    if (entete.size() != 4 || entete[0] != "lieu" ||
        !lireEntierPositif(entete[3], prochain)) {
        return refuser("REFUS ENTETE");
    }
    if (entete[2] != "1") {
        return refuser("REFUS VERSION");
    }

    std::set<long long> charges;
    int ignores = 0;
    int corriges = 0;
    int k = 1;

    while (std::getline(std::cin, ligne)) {
        ++k;
        const std::vector<std::string> mots = decouper(ligne);
        long long id = 0;
        float v[10] = {};

        bool lisible = mots.size() == 13 && mots[0] == "element" &&
                       lireEntierPositif(mots[1], id);
        for (int i = 0; lisible && i < 10; ++i) {
            lisible = lireNombre(mots[3 + i], v[i]);
        }

        const char* raison = nullptr;
        double n = 0.0;
        if (!lisible) {
            raison = "TRONQUEE";
        } else if (mots[2] != "cube" && mots[2] != "plan" && mots[2] != "sphere") {
            raison = "FORME";
        } else if (charges.count(id) > 0) {
            raison = "DOUBLON";
        } else if (v[7] <= 0.0f || v[8] <= 0.0f || v[9] <= 0.0f) {
            raison = "TAILLE";
        } else {
            for (int i = 3; i < 7; ++i) {
                n += static_cast<double>(v[i]) * v[i];
            }
            n = std::sqrt(n);
            if (n < 0.000001) {
                raison = "ORIENTATION";
            }
        }

        if (raison != nullptr) {
            std::printf("%d IGNOREE %s\n", k, raison);
            ++ignores;
            continue;
        }

        charges.insert(id);
        if (std::fabs(n - 1.0) > 0.001) {
            std::printf("%d CORRIGEE %.4f %.4f %.4f %.4f\n", k,
                        v[3] / n, v[4] / n, v[5] / n, v[6] / n);
            ++corriges;
        } else {
            std::printf("%d OK\n", k);
        }
    }

    long long p = prochain;
    if (!charges.empty() && *charges.rbegin() + 1 > p) {
        p = *charges.rbegin() + 1;
    }
    std::printf("CHARGES %d IGNORES %d CORRIGES %d\n",
                static_cast<int>(charges.size()), ignores, corriges);
    std::printf("PROCHAIN %lld\n", p);
    return 0;
}
