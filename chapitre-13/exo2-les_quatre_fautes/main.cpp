#include <cmath>
#include <iostream>

int main()
{
    long long v = 0;
    long long n = 0;
    if (!(std::cin >> v >> n) || n <= 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    const double pi = 3.14159265358979323846;
    const double dv = static_cast<double>(v);

    long long nbPlonge = 0;
    long long nbMonte = 0;
    long long nbLent = 0;
    long long nbRoule = 0;
    long long nbGarde = 0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0, tangage = 0, roulis = 0;
        if (!(std::cin >> lacet >> tangage >> roulis)) {
            break;
        }

        const double rl = static_cast<double>(lacet) * pi / 180.0;
        const double rt = static_cast<double>(tangage) * pi / 180.0;
        const double rr = static_cast<double>(roulis) * pi / 180.0;

        const double fx = -std::cos(rt) * std::sin(rl);
        const double fy = std::sin(rt);
        const double fz = -std::cos(rt) * std::cos(rl);
        const double ry = std::sin(rr) * std::cos(rt);

        const double horizontale = std::sqrt(fx * fx + fz * fz);

        const long long vy = std::llround(dv * fy);
        const long long h = std::llround(dv * horizontale);
        const long long ly = std::llround(dv * ry);

        const bool plonge = vy < 0;
        const bool monte = vy > 0;
        const bool lent = h < v;
        const bool roule = ly != 0;
        const bool garde = horizontale <= 0.0001;

        std::cout << i << " " << vy << " " << h << " " << ly;
        if (plonge) { std::cout << " PLONGE"; ++nbPlonge; }
        if (monte)  { std::cout << " MONTE";  ++nbMonte; }
        if (lent)   { std::cout << " LENT";   ++nbLent; }
        if (roule)  { std::cout << " ROULE";  ++nbRoule; }
        if (garde)  { std::cout << " GARDE";  ++nbGarde; }
        if (!(plonge || monte || lent || roule || garde)) {
            std::cout << " AUCUNE";
        }
        std::cout << "\n";
    }

    std::cout << "PLONGE " << nbPlonge << " MONTE " << nbMonte
              << " LENT " << nbLent << " ROULE " << nbRoule
              << " GARDE " << nbGarde << "\n";
    return 0;
}