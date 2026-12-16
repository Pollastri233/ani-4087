#include <cstdlib>
#include <iostream>

// Pas de rotation : moitie de l'ecart, tronquee vers zero, au moins 1 si l'ecart n'est pas nul
long long pas(long long ecart) {
    long long p = ecart / 2;
    if (p == 0 && ecart != 0) {
        p = (ecart > 0) ? 1 : -1;
    }
    return p;
}

int main() {
    long long A = 0, T = 0, K = 0;
    std::cin >> A >> T >> K;

    long long lacetM = 0, lacetT = 0;
    long long luM = -1, luT = -1;          // -1 : jamais lu

    for (long long t = 0; t <= K; ++t) {
        if (t > 0) {
            lacetM += pas(A - lacetM);     // monde : l'ecart depend du lacet
            lacetT += pas(A);              // tete : l'ecart vaut toujours A
        }

        long long ecartM = A - lacetM;
        long long ecartT = A;

        std::cout << t << ' ' << lacetM << ' ' << ecartM << ' '
                  << lacetT << ' ' << ecartT << '\n';

        if (luM < 0 && std::llabs(ecartM) <= T) {
            luM = t;
        }
        if (luT < 0 && std::llabs(ecartT) <= T) {
            luT = t;
        }
    }

    if (luM < 0) {
        std::cout << "MONDE JAMAIS\n";
    } else {
        std::cout << "MONDE LU " << luM << '\n';
    }

    if (luT < 0) {
        std::cout << "TETE JAMAIS\n";
    } else {
        std::cout << "TETE LU " << luT << '\n';
    }
    return 0;
}