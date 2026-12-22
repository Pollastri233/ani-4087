#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <vector>

struct Pose
{
    long long t, x, lacet;
};

int main()
{
    std::size_t n = 0;
    std::cin >> n;

    std::vector<Pose> poses(n);
    for (Pose& p : poses)
    {
        std::cin >> p.t >> p.x >> p.lacet;
    }

    int m = 0;
    std::cin >> m;

    std::size_t j = 0;
    long long brutPrecedent = 0;
    double lissePrecedent = 0.0;
    double sautBrut = 0.0;
    double sautLisse = 0.0;

    std::cout << std::fixed << std::setprecision(1);

    for (int i = 0; i < m; ++i)
    {
        long long u = 0;
        std::cin >> u;

        // j : derniere pose recue a l'instant u (ou la premiere)
        while (j + 1 < n && poses[j + 1].t <= u)
        {
            ++j;
        }
        const Pose& a = poses[j];

        double x = static_cast<double>(a.x);
        double lacet = static_cast<double>(a.lacet);

        if (u > a.t && j + 1 < n)
        {
            const Pose& b = poses[j + 1];
            const double f = static_cast<double>(u - a.t) / static_cast<double>(b.t - a.t);
            x += f * static_cast<double>(b.x - a.x);

            // Ecart de lacet par le chemin le plus court, entre -180 et 180
            const long long e = (b.lacet - a.lacet + 540) % 360 - 180;
            lacet = std::fmod(lacet + f * static_cast<double>(e), 360.0);
            if (lacet < 0.0)
            {
                lacet += 360.0;
            }
            if (lacet >= 359.95)
            {
                lacet = 0.0;
            }
        }

        if (i > 0)
        {
            sautBrut = std::max(sautBrut, std::fabs(static_cast<double>(a.x - brutPrecedent)));
            sautLisse = std::max(sautLisse, std::fabs(x - lissePrecedent));
        }
        brutPrecedent = a.x;
        lissePrecedent = x;

        std::cout << u << " BRUT " << a.x << ' ' << a.lacet << " LISSE " << x << ' ' << lacet << '\n';
    }

    std::cout << "SAUT_MAX BRUT " << sautBrut << " LISSE " << sautLisse << '\n';
    return 0;
}
