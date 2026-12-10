#include <iostream>

int main()
{
    long long seuil = 0;
    long long cran = 0;
    long long n = 0;

    if (!(std::cin >> seuil >> cran >> n)) {
        return 0;
    }

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;
    long long cumul = 0;
    long long crans = 0;
    long long sansArmement = 0;

    for (long long i = 1; i <= n; ++i) {
        long long a = 0;
        std::cin >> a;

        const long long absolu = a < 0 ? -a : a;
        long long pivot = 0;

        if (absolu > seuil) {
            ++sansArmement;
        }

        if (!arme && absolu > seuil) {
            pivot = a > 0 ? cran : -cran;
            arme = true;
        } else if (arme && 2 * absolu < seuil) {
            arme = false;
        }

        if (pivot != 0) {
            ++crans;
        }

        cumul += pivot;
        const long long lacet = ((cumul % 360) + 360) % 360;

        std::cout << i << ' ' << pivot << ' ' << lacet << '\n';
    }

    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << '\n';
    return 0;
}