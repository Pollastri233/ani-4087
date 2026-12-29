#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Mur {
    int id;
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::map<int, Mur> lieu;
    std::vector<Mur> faites;
    std::vector<Mur> defaites;
    int boutonAvant = 0;
    int prochain = 1;
    long long debutX = 0;
    long long debutZ = 0;
    long long courantX = 0;
    long long courantZ = 0;

    for (int t = 1; t <= n; ++t) {
        std::string mot;
        std::cin >> mot;
        const char* phase = "VISEE";

        if (mot == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                const Mur mur = faites.back();
                faites.pop_back();
                lieu.erase(mur.id);
                defaites.push_back(mur);
                phase = "ANNULE";
            }
        } else if (mot == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                const Mur mur = defaites.back();
                defaites.pop_back();
                lieu[mur.id] = mur;
                faites.push_back(mur);
                phase = "REFAIT";
            }
        } else {
            const int bouton = std::atoi(mot.c_str());
            long long x = 0;
            long long z = 0;
            std::cin >> x >> z;

            if (bouton == 1 && boutonAvant == 0) {
                debutX = x;
                debutZ = z;
                courantX = x;
                courantZ = z;
                phase = "DEBUT";
            } else if (bouton == 1) {
                courantX = x;
                courantZ = z;
                phase = "APERCU";
            } else if (boutonAvant == 1) {
                const long long dx = courantX - debutX;
                const long long dz = courantZ - debutZ;
                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    const Mur mur = {prochain, debutX, debutZ, courantX, courantZ};
                    ++prochain;
                    lieu[mur.id] = mur;
                    faites.push_back(mur);
                    defaites.clear();
                    phase = "POSE";
                }
            }
            boutonAvant = bouton;
        }

        std::printf("%d %s %d %d %d\n", t, phase,
                    static_cast<int>(lieu.size()),
                    static_cast<int>(faites.size()),
                    static_cast<int>(defaites.size()));
    }

    if (lieu.empty()) {
        std::printf("AUCUN\n");
    }
    for (const auto& paire : lieu) {
        const Mur& mur = paire.second;
        std::printf("MUR %d %lld %lld %lld %lld\n", mur.id, mur.x1, mur.z1,
                    mur.x2, mur.z2);
    }
    return 0;
}
