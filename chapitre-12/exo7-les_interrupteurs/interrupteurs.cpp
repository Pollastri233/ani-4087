#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Poste
{
    std::string nom;
    long long cost = 0;
};

int main()
{
    long long tout = 0;
    int N = 0;
    std::cin >> tout >> N;

    std::vector<Poste> postes;
    long long somme = 0;

    for (int i = 0; i < N; ++i)
    {
        Poste p;
        long long t = 0;
        std::cin >> p.nom >> t;
        p.cost = tout - t;
        somme += p.cost;
        postes.push_back(p);
    }

    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste& a, const Poste& b) { return a.cost > b.cost; });

    for (std::size_t i = 0; i < postes.size(); ++i)
    {
        std::cout << i + 1 << " " << postes[i].nom << " " << postes[i].cost << "\n";
    }

    std::cout << "TOTAL " << somme << "\n";
    std::cout << "RESTE " << tout - somme << "\n";
    return 0;
}
