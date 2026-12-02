#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

static void afficher(const std::string& nom, std::vector<long long> colonne)
{
    std::sort(colonne.begin(), colonne.end());
    const std::vector<long long>::size_type place = (colonne.size() - 1) / 2;
    std::cout << nom << " MEDIANE " << colonne[place]
              << " MAX " << colonne.back() << "\n";
}

int main()
{
    long long n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    std::vector<long long> g, c, o, e, l;
    for (long long i = 0; i < n; ++i) {
        long long vg = 0, vc = 0, vo = 0, ve = 0, vl = 0;
        if (!(std::cin >> vg >> vc >> vo >> ve >> vl)) {
            break;
        }
        g.push_back(vg);
        c.push_back(vc);
        o.push_back(vo);
        e.push_back(ve);
        l.push_back(vl);
    }

    if (g.empty()) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    afficher("GPU", g);
    afficher("CPU", c);
    afficher("ORDRES", o);
    afficher("ELIMINES", e);
    afficher("LOTS", l);

    std::vector<long long> gt = g;
    std::vector<long long> ct = c;
    std::sort(gt.begin(), gt.end());
    std::sort(ct.begin(), ct.end());
    const long long medG = gt[(gt.size() - 1) / 2];
    const long long medC = ct[(ct.size() - 1) / 2];

    if (medG > medC) {
        std::cout << "LIMITE CARTE\n";
    } else if (medC > medG) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }
    return 0;
}