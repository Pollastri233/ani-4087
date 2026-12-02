#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

long long mediane(std::vector<long long> valeurs)
{
    if (valeurs.empty())
    {
        return 0;
    }
    std::sort(valeurs.begin(), valeurs.end());
    return valeurs[(valeurs.size() - 1) / 2];
}

int main()
{
    long long B = 0;
    int R = 0;
    std::cin >> B >> R;

    if (R <= 0)
    {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int s = 0; s < R; ++s)
    {
        std::string nom;
        int n = 0;
        std::cin >> nom >> n;

        std::vector<long long> cartes;
        std::vector<long long> processeurs;
        std::vector<long long> intervalles;

        for (int k = 0; k < n; ++k)
        {
            long long g = 0;
            long long c = 0;
            long long i = 0;
            std::cin >> g >> c >> i;
            cartes.push_back(g);
            processeurs.push_back(c);
            intervalles.push_back(i);
        }

        long long g = mediane(cartes);
        long long c = mediane(processeurs);
        long long i = mediane(intervalles);
        long long cadence = (i > 0) ? 1000000 / i : 0;

        bool grandG = 2 * g > B;
        bool grandC = 2 * c > B;

        std::string verdict;
        if (grandG && grandC)
        {
            verdict = "LES_DEUX";
        }
        else if (grandG)
        {
            verdict = "CARTE";
        }
        else if (grandC)
        {
            verdict = "PROCESSEUR";
        }
        else if (i > B)
        {
            verdict = "ATTENTE";
        }
        else
        {
            verdict = "DANS_LE_BUDGET";
        }

        std::cout << nom << " GPU " << g << " CPU " << c
                  << " INTERVALLE " << i << " CADENCE " << cadence
                  << " " << verdict << "\n";
    }
    return 0;
}
