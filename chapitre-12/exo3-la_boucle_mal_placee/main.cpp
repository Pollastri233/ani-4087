#include <iostream>
#include <string>

int main()
{
    long long v = 0, dt = 0, t = 0;
    if (!(std::cin >> v >> dt >> t)) {
        return 0;
    }

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::cout << "ATTENDUE " << (t * v * dt) << "\n";

    long long fausses = 0;
    for (long long i = 1; i <= n; ++i) {
        long long e = 0, k = 1;
        std::string d;
        if (!(std::cin >> e >> d >> k)) {
            break;
        }
        const long long u = (d == "DEDANS") ? e : 1;
        const long long position = t * u * v * dt / k;

        const char* verdict = "JUSTE";
        if (u > k) {
            verdict = "TROP_VITE";
            ++fausses;
        } else if (u < k) {
            verdict = "TROP_LENT";
            ++fausses;
        }

        std::cout << i << " MAJ " << u << " POSITION " << position
                  << " " << verdict << "\n";
    }

    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}