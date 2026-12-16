#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <utility>

int main() {
    long long hx = 0, hy = 0, hz = 0, sx = 0, sy = 0, sz = 0;
    std::string mode;
    int n = 0;
    std::cin >> hx >> hy >> hz >> sx >> sy >> sz >> mode >> n;

    const double PI = std::acos(-1.0);

    // Vecteur de la tete a la source, en metres
    double vx = (sx - hx) / 100.0;
    double vy = (sy - hy) / 100.0;
    double vz = (sz - hz) / 100.0;
    double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    double att = (dist > 1.0) ? 1.0 / dist : 1.0;      // plancher d'un metre
    bool confondus = (hx == sx && hy == sy && hz == sz);

    std::set<std::pair<long long, long long>> couples;
    long long premier = 0;

    for (int i = 0; i < n; ++i) {
        long long lacet = 0;
        std::cin >> lacet;
        if (i == 0) {
            premier = lacet;
        }

        long long utilise = (mode == "FIGEE") ? premier : lacet;
        double L = utilise * PI / 180.0;                // degres -> radians

        double g = 1.0;
        double d = 1.0;
        if (!confondus) {
            double c = (vx * std::cos(L) - vz * std::sin(L)) / dist;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        const char* cote = "INCERTAIN";
        if (d > 1.3 * g) {
            cote = "DROITE";
        } else if (g > 1.3 * d) {
            cote = "GAUCHE";
        }

        long long gm = std::llround(g * 1000.0);        // en milliemes
        long long dm = std::llround(d * 1000.0);
        couples.insert({gm, dm});

        std::cout << lacet << ' ' << std::fixed << std::setprecision(3)
                  << gm / 1000.0 << ' ' << dm / 1000.0 << ' ' << cote << '\n';
    }

    std::cout << "DIFFERENTES " << couples.size() << '\n';
    return 0;
}