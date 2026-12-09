#include <cmath>
#include <iostream>

int main()
{
    long long v = 0;
    long long dz = 0;
    if (!(std::cin >> v >> dz)) {
        return 0;
    }

    long long n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    const double pi = 3.14159265358979323846;
    const double m = static_cast<double>(dz) / 1000.0;

    double x = 0.0;
    double z = 0.0;
    double distance = 0.0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0, tangage = 0, sx = 0, sy = 0, dt = 0;
        if (!(std::cin >> lacet >> tangage >> sx >> sy >> dt)) {
            break;
        }

        const char* etat = "MARCHE";

        if (sx * sx + sy * sy < dz * dz) {
            etat = "ZONE_MORTE";
        } else {
            const double lac = static_cast<double>(lacet) * pi / 180.0;
            const double tan = static_cast<double>(tangage) * pi / 180.0;

            double fx = -std::sin(lac) * std::cos(tan);
            double fz = -std::cos(lac) * std::cos(tan);
            const double l = std::sqrt(fx * fx + fz * fz);

            if (l <= 0.0001) {
                etat = "VERTICAL";
            } else {
                fx /= l;
                fz /= l;
                const double rx = -fz;
                const double rz = fx;

                const double a =
                    std::sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
                const double u = (a - m) / (1.0 - m);
                const double d = static_cast<double>(v) * u *
                                 static_cast<double>(dt) / 1000.0;

                const double nx = static_cast<double>(sx) / (1000.0 * a);
                const double ny = static_cast<double>(sy) / (1000.0 * a);

                const double px = (fx * ny + rx * nx) * d;
                const double pz = (fz * ny + rz * nx) * d;

                x += px;
                z += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }

        std::cout << i << " " << std::llround(x) << " " << std::llround(z)
                  << " " << etat << "\n";
    }

    std::cout << "DISTANCE " << std::llround(distance) << "\n";
    return 0;
}