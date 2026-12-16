#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    long long L = 0, C = 0;
    long long px = 0, pz = 0, nx = 0, nz = 0, h = 0;
    long long P = 0;
    std::cin >> L >> C >> px >> pz >> nx >> nz >> h >> P;

    const double PI = std::acos(-1.0);
    const double D = static_cast<double>(L) / C;   // pixels par degre
    const double A = 20.0 / D;                     // angle minimal lisible, en degres

    long long lisibles = 0;
    long long maxCarre = -1;                       // -1 : aucune position retenue

    for (long long i = 1; i <= P; ++i) {
        long long x = 0, z = 0;
        std::cin >> x >> z;

        long long vx = x - px;
        long long vz = z - pz;

        if (vx * nx + vz * nz <= 0) {              // produit scalaire : derriere ou dans le plan
            std::cout << i << " DOS\n";
            continue;
        }

        long long carre = vx * vx + vz * vz;
        double d = std::sqrt(static_cast<double>(carre));

        if (carre < 250000) {                      // moins de 500 mm
            std::cout << i << ' ' << std::llround(d) << " TROP_PRES\n";
            continue;
        }

        if (carre > maxCarre) {
            maxCarre = carre;
        }

        double a = 2.0 * std::atan(h / (2.0 * d)) * 180.0 / PI;
        double p = a * D;

        const char* verdict = "LISIBLE";
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        std::cout << i << ' ' << std::llround(d) << ' '
                  << std::fixed << std::setprecision(1) << p << ' '
                  << verdict << '\n';
    }

    std::cout << "LISIBLE " << lisibles << " SUR " << P << '\n';

    if (maxCarre < 0) {
        std::cout << "HAUTEUR_MIN AUCUNE\n";
    } else {
        double dMax = std::sqrt(static_cast<double>(maxCarre));
        double m = 2.0 * dMax * std::tan(A * PI / 180.0 / 2.0);
        std::cout << "HAUTEUR_MIN " << static_cast<long long>(std::ceil(m)) << '\n';
    }
    return 0;
}