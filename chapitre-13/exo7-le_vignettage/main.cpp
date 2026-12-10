#include <iostream>

int main()
{
    long long vmax = 1, F = 0, Pf = 1, Po = 1, hz = 1, N = 0;
    std::cin >> vmax >> F >> Pf >> Po >> hz >> N;

    long long c = 0;
    long long maxi = 0;
    long long sombres = 0;

    for (long long i = 1; i <= N; ++i)
    {
        long long v = 0;
        std::cin >> v;
        if (v > vmax)
        {
            v = vmax;
        }
        long long cible = F * v / vmax;

        if (cible > c)
        {
            c += Pf;
            if (c > cible)
            {
                c = cible;
            }
        }
        else if (cible < c)
        {
            c -= Po;
            if (c < cible)
            {
                c = cible;
            }
        }

        if (c > maxi)
        {
            maxi = c;
        }
        if (c > 0)
        {
            ++sombres;
        }
        std::cout << i << ' ' << cible << ' ' << c << '\n';
    }

    long long nf = (F + Pf - 1) / Pf;
    long long no = (F + Po - 1) / Po;
    std::cout << "FERMETURE " << nf << " IMAGES " << nf * 1000 / hz << " MS\n";
    std::cout << "OUVERTURE " << no << " IMAGES " << no * 1000 / hz << " MS\n";
    std::cout << "MAX " << maxi << " IMAGES_ASSOMBRIES " << sombres << '\n';
    return 0;
}