#include <cstdlib>
#include <iostream>

namespace {

struct Resultat {
    long long distance = 0;
    long long saut = 0;
    long long image = 0;
};

void mettreAJour(Resultat& r, long long deplacement, long long numero)
{
    r.distance += deplacement;
    const long long absolu = deplacement < 0 ? -deplacement : deplacement;
    if (absolu > r.saut) {
        r.saut = absolu;
        r.image = numero;
    }
}

void afficher(const char* nom, const Resultat& r)
{
    std::cout << nom << " DISTANCE " << r.distance << " SAUT " << r.saut
              << " IMAGE ";
    if (r.saut == 0) {
        std::cout << "AUCUNE";
    } else {
        std::cout << r.image;
    }
    std::cout << '\n';
}

} // namespace

int main()
{
    long long v = 0;
    long long borne = 0;
    long long remplacement = 0;
    long long t0 = 0;
    long long n = 0;

    if (!(std::cin >> v >> borne >> remplacement >> t0 >> n)) {
        return 0;
    }

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    Resultat sansBorne;
    Resultat avecBorne;
    long long remplaces = 0;
    long long precedent = t0;

    for (long long i = 1; i <= n; ++i) {
        long long t = 0;
        long long p = 0;
        std::cin >> t >> p;

        const long long pas = t - precedent;
        precedent = t;

        long long pasBorne = pas;
        if (pas < 0 || pas > borne) {
            pasBorne = remplacement;
            ++remplaces;
        }

        mettreAJour(sansBorne, v * pas * p, i);
        mettreAJour(avecBorne, v * pasBorne * p, i);
    }

    afficher("SANS_BORNE", sansBorne);
    afficher("AVEC_BORNE", avecBorne);
    std::cout << "REMPLACES " << remplaces << '\n';
    return 0;
}