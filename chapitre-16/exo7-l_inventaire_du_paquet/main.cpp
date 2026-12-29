#include <cstdio>
#include <iostream>
#include <string>

int main() {
    const long long seuil = 102400;
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long total = 0;
    long long gain = 0;
    int listes = 0;

    for (int i = 0; i < n; ++i) {
        std::string chemin;
        std::string type;
        long long octets = 0;
        std::cin >> chemin >> octets >> type;

        long long livree = 0;
        long long employee = 0;
        std::string config;
        if (type == "TEXTURE") {
            std::cin >> livree >> employee;
        } else if (type == "EXECUTABLE") {
            std::cin >> config;
        }

        total += octets;
        if (octets <= seuil) {
            continue;
        }
        ++listes;
        std::printf("%s %lld ", chemin.c_str(), octets);

        if (type == "TEXTURE") {
            if (livree > employee) {
                const long long cote = livree / employee;
                const long long r = cote * cote;
                gain += octets - octets / r;
                std::printf("REDUIRE %lld\n", r);
            } else {
                std::printf("NECESSAIRE\n");
            }
        } else if (type == "EXECUTABLE") {
            std::printf("%s\n", config == "Debug" ? "REFAIRE_EN_RELEASE"
                                                  : "NECESSAIRE");
        } else {
            std::printf("A_JUSTIFIER\n");
        }
    }

    if (listes == 0) {
        std::printf("AUCUN\n");
    }
    std::printf("TOTAL %lld\n", total);
    std::printf("GAIN %lld\n", gain);
    std::printf("APRES %lld\n", total - gain);
    return 0;
}
