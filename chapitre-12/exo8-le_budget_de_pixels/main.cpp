#include <iostream>
#include <string>
#include <vector>

int main()
{
    int N = 0;
    std::cin >> N;

    if (N <= 0)
    {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<std::string> noms;
    std::vector<long long> debits;

    for (int i = 0; i < N; ++i)
    {
        std::string nom;
        long long w = 0;
        long long h = 0;
        long long y = 0;
        long long f = 0;
        std::cin >> nom >> w >> h >> y >> f;

        long long debit = w * h * y * f;
        noms.push_back(nom);
        debits.push_back(debit);

        std::cout << nom << " DEBIT " << debit << "\n";
    }

    for (std::size_t i = 0; i < noms.size(); ++i)
    {
        std::cout << "RAPPORT " << noms[i] << " " << debits[i] * 100 / debits[0] << "\n";
    }

    std::size_t meilleur = 0;
    for (std::size_t i = 1; i < debits.size(); ++i)
    {
        if (debits[i] > debits[meilleur])
        {
            meilleur = i;
        }
    }

    std::cout << "PLUS_GOURMAND " << noms[meilleur] << "\n";
    return 0;
}
