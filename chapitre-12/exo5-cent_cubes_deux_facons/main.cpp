#include <iostream>
#include <string>
#include <vector>

struct Groupe {
    std::string maillage;
    std::string materiau;
    long long n;
};

int main()
{
    long long e = 1, m = 1, c = 0;
    if (!(std::cin >> e >> m >> c)) {
        return 0;
    }
    if (m < 1) {
        m = 1;
    }

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::vector<Groupe> groupes;
    for (long long i = 0; i < n; ++i) {
        std::string maillage;
        std::string materiau;
        if (!(std::cin >> maillage >> materiau)) {
            n = i;
            break;
        }
        bool trouve = false;
        for (std::vector<Groupe>::size_type g = 0; g < groupes.size(); ++g) {
            if (groupes[g].maillage == maillage && groupes[g].materiau == materiau) {
                ++groupes[g].n;
                trouve = true;
                break;
            }
        }
        if (!trouve) {
            Groupe nouveau = {maillage, materiau, 1};
            groupes.push_back(nouveau);
        }
    }

    long long sommeK = 0;
    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
    } else {
        for (std::vector<Groupe>::size_type g = 0; g < groupes.size(); ++g) {
            const long long k = (groupes[g].n + m - 1) / m;
            sommeK += k;
            std::cout << "GROUPE " << groupes[g].maillage << " "
                      << groupes[g].materiau << " " << groupes[g].n
                      << " ORDRES " << k << "\n";
        }
    }

    const long long o1 = e * n;
    const long long o2 = e * sommeK;
    const long long x1 = o1 * c;
    const long long x2 = o2 * c;

    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << "\n";
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << "\n";
    std::cout << "GAIN " << (x1 - x2) << "\n";
    return 0;
}