#include <algorithm>
#include <iostream>

// Etat d'un recepteur : dernier paquet applique et statistiques
struct Recepteur
{
    bool vide = true;
    long long numero = 0;
    long long position = 0;
    int bonds = 0;
    long long reculMax = 0;

    void appliquer(long long n, long long x)
    {
        if (!vide)
        {
            if (n < numero)
            {
                ++bonds;
            }
            reculMax = std::max(reculMax, position - x);
        }
        vide = false;
        numero = n;
        position = x;
    }
};

int main()
{
    int total = 0;
    std::cin >> total;

    Recepteur sans;
    Recepteur avec;
    long long plusGrand = 0;
    int desordre = 0;
    int jetes = 0;

    for (int i = 1; i <= total; ++i)
    {
        long long n = 0;
        long long x = 0;
        std::cin >> n >> x;

        if (i > 1 && n < plusGrand)
        {
            ++desordre;
        }
        plusGrand = std::max(plusGrand, n);

        sans.appliquer(n, x);
        std::cout << i << ' ' << n << " SANS " << sans.position << " AVEC ";

        if (!avec.vide && n < avec.numero)
        {
            ++jetes;
            std::cout << "JETE\n";
        }
        else
        {
            avec.appliquer(n, x);
            std::cout << avec.position << '\n';
        }
    }

    std::cout << "BONDS SANS " << sans.bonds << " AVEC " << avec.bonds << '\n';
    std::cout << "RECUL_MAX SANS " << sans.reculMax << " AVEC " << avec.reculMax << '\n';
    std::cout << "DESORDRE " << desordre << " SUR " << total << '\n';
    std::cout << "JETES " << jetes << '\n';
    return 0;
}
