#include <iostream>
#include <string>

int main()
{
    std::string type;
    long long x = 0;
    long long y = 0;
    if (!(std::cin >> type >> x >> y)) {
        return 0;
    }

    long long w = x;
    long long h = y;
    if (type == "SIM") {
        w = x / 2;
    }
    std::cout << "RECOMMANDE " << w << " " << h << "\n";

    long long a = 0;
    long long b = 0;
    long long t = 0;
    std::cin >> a >> b >> t;

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    bool trouve = false;
    long long meilleure = 0;

    for (long long i = 0; i < n; ++i) {
        long long s = 0;
        if (!(std::cin >> s)) {
            break;
        }
        if (s < 20) {
            s = 20;
        }
        if (s > 200) {
            s = 200;
        }

        long long lw = w * s / 100;
        long long lh = h * s / 100;
        if (lw < 64) {
            lw = 64;
        }
        if (lh < 64) {
            lh = 64;
        }

        const long long p = lw * lh;
        const long long gpu = a + b * p / 1000000;
        const bool ok = (gpu <= t);

        std::cout << s << " " << lw << " " << lh << " " << p << " " << gpu
                  << " " << (ok ? "OK" : "TROP") << "\n";

        if (ok && (!trouve || s > meilleure)) {
            trouve = true;
            meilleure = s;
        }
    }

    if (trouve) {
        std::cout << "MEILLEURE " << meilleure << "\n";
    } else {
        std::cout << "MEILLEURE AUCUNE\n";
    }
    return 0;
}