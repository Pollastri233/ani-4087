#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    long long L = 0, C = 0, N = 0;
    std::cin >> L >> C >> N;

    const double PI = std::acos(-1.0);
    const double D = static_cast<double>(L) / C;   // pixels par degre
    const double A = 20.0 / D;                     // angle minimal lisible, en degres
    long long lisibles = 0;

    for (long long i = 0; i < N; ++i) {
        long long h = 0, d = 0;
        std::cin >> h >> d;

        double a = 2.0 * std::atan(h / (2.0 * d)) * 180.0 / PI;   // radians -> degres
        double p = a * D;                                         // pixels couverts

        const char* verdict = "LISIBLE";
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        double m = 2.0 * d * std::tan(A * PI / 180.0 / 2.0);      // degres -> radians

        std::cout << h << ' ' << d << ' '
                  << std::fixed << std::setprecision(1) << p << ' '
                  << verdict << ' '
                  << static_cast<long long>(std::ceil(m)) << '\n';
    }

    std::cout << "LISIBLES " << lisibles << " SUR " << N << '\n';
    return 0;
}