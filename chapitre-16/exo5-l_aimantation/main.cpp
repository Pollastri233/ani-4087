#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Mur {
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

static long long aimanter(long long v, long long pas) {
    const long long absolu = v < 0 ? -v : v;
    const long long multiple = (2 * absolu + pas) / (2 * pas) * pas;
    return v < 0 ? -multiple : multiple;
}

static long long racineEntiere(long long valeur) {
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(valeur)));
    while (r > 0 && r * r > valeur) {
        --r;
    }
    while ((r + 1) * (r + 1) <= valeur) {
        ++r;
    }
    return r;
}

int main() {
    long long pas = 0;
    int n = 0;
    if (!(std::cin >> pas >> n)) {
        return 0;
    }

    std::vector<Mur> murs;
    for (int i = 0; i < n; ++i) {
        std::string mode;
        Mur mur = {0, 0, 0, 0};
        std::cin >> mode >> mur.x1 >> mur.z1 >> mur.x2 >> mur.z2;
        if (mode == "AIMANTE") {
            mur.x1 = aimanter(mur.x1, pas);
            mur.z1 = aimanter(mur.z1, pas);
            mur.x2 = aimanter(mur.x2, pas);
            mur.z2 = aimanter(mur.z2, pas);
        }
        murs.push_back(mur);
        std::printf("%d %lld %lld %lld %lld\n", i + 1, mur.x1, mur.z1,
                    mur.x2, mur.z2);
    }

    int joints = 0;
    long long fenteMax = 0;
    for (std::size_t i = 0; i < murs.size(); ++i) {
        const Mur& courant = murs[i];
        const Mur& suivant = murs[(i + 1) % murs.size()];
        const long long ex = suivant.x1 - courant.x2;
        const long long ez = suivant.z1 - courant.z2;
        if (ex == 0 && ez == 0) {
            ++joints;
        }
        const long long fente = racineEntiere(ex * ex + ez * ez);
        if (fente > fenteMax) {
            fenteMax = fente;
        }
    }

    std::printf("JOINTS %d SUR %d\n", joints, static_cast<int>(murs.size()));
    std::printf("FENTE_MAX %lld\n", fenteMax);
    return 0;
}
