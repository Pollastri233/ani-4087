#include <cmath>
#include <cstdlib>
#include <iostream>

// Racine carree entiere, arrondie vers le bas
long long racine(long long n) {
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (r * r > n) {
        --r;
    }
    while ((r + 1) * (r + 1) <= n) {
        ++r;
    }
    return r;
}

const char* cote(long long R) {
    return (R > 0) ? "DROITE" : (R < 0) ? "GAUCHE" : "AXE";
}

int main() {
    long long sx = 0, sz = 0;
    int n = 0;
    std::cin >> sx >> sz >> n;

    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};

    long long decalageX = 0, decalageZ = 0;    // decalage de monde
    long long ecartMax = 0;

    for (int t = 1; t <= n; ++t) {
        long long hx = 0, hz = 0, k = 0, mx = 0, mz = 0;
        std::cin >> hx >> hz >> k >> mx >> mz;

        // Le deplacement s'ajoute AVANT tout calcul
        decalageX += mx;
        decalageZ += mz;

        int q = static_cast<int>(((k % 4) + 4) % 4);

        // AVEC : tete + decalage
        long long ax = sx - (hx + decalageX);
        long long az = sz - (hz + decalageZ);
        // SANS : tete seule (l'oubli)
        long long bx = sx - hx;
        long long bz = sz - hz;

        long long distAvec = racine(ax * ax + az * az);
        long long distSans = racine(bx * bx + bz * bz);

        long long ecart = std::llabs(distAvec - distSans);
        if (ecart > ecartMax) {
            ecartMax = ecart;
        }

        std::cout << t << " AVEC " << distAvec << ' '
                  << cote(ax * droiteX[q] + az * droiteZ[q])
                  << " SANS " << distSans << ' '
                  << cote(bx * droiteX[q] + bz * droiteZ[q]) << '\n';
    }

    std::cout << "ECART_MAX " << ecartMax << '\n';
    return 0;
}