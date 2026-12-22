#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

const char* etat(long long position, long long w)
{
    return std::llabs(position) > w ? "DEHORS" : "DEDANS";
}

int main()
{
    long long borne = 0, disparition = 0, w = 0;
    long long t1 = 0, x1 = 0, t2 = 0, x2 = 0;
    int m = 0;
    std::cin >> borne >> disparition >> w >> t1 >> x1 >> t2 >> x2 >> m;

    // Vitesse en nombre a virgule, en mm par ms
    const double v = static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

    int dehorsSans = 0;
    int dehorsAvec = 0;

    for (int i = 0; i < m; ++i)
    {
        long long u = 0;
        std::cin >> u;
        const long long e = u - t2;

        const long long sans = std::llround(x2 + v * static_cast<double>(e));
        std::cout << u << " SANS " << sans << ' ' << etat(sans, w) << " AVEC ";
        if (std::llabs(sans) > w)
        {
            ++dehorsSans;
        }

        if (e > disparition)
        {
            std::cout << "ABSENT\n";
        }
        else
        {
            // La borne limite le temps ecoule, pas la position
            const long long avec = std::llround(x2 + v * static_cast<double>(std::min(e, borne)));
            std::cout << avec << ' ' << etat(avec, w) << '\n';
            if (std::llabs(avec) > w)
            {
                ++dehorsAvec;
            }
        }
    }

    std::cout << "DEHORS SANS " << dehorsSans << " AVEC " << dehorsAvec << '\n';
    return 0;
}
