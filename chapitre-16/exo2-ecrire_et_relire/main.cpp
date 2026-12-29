#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    const int chiffres[2] = {6, 9};
    int perdus[2] = {0, 0};
    int differents[2] = {0, 0};

    for (int i = 1; i <= n; ++i) {
        std::string mot;
        std::cin >> mot;
        const float v = std::strtof(mot.c_str(), nullptr);

        std::printf("%d", i);
        for (int j = 0; j < 2; ++j) {
            const int k = chiffres[j];
            char t1[64];
            char t2[64];

            std::snprintf(t1, sizeof t1, "%.*g", k, v);
            const float r = std::strtof(t1, nullptr);
            std::snprintf(t2, sizeof t2, "%.*g", k, r);

            const bool garde = (r == v);
            const bool meme = (std::string(t1) == t2);
            if (!garde) {
                ++perdus[j];
            }
            if (!meme) {
                ++differents[j];
            }

            std::printf(" %s %s %s", t1, garde ? "GARDE" : "PERDU",
                        meme ? "MEME" : "DIFFERENT");
        }
        std::printf("\n");
    }

    std::printf("SIX PERDUS %d DIFFERENTS %d\n", perdus[0], differents[0]);
    std::printf("NEUF PERDUS %d DIFFERENTS %d\n", perdus[1], differents[1]);
    return 0;
}
