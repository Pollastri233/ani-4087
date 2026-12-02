#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    long long B = 0;
    long long L = 0;
    int N = 0;
    std::cin >> B >> L >> N;

    if (N <= 0)
    {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    std::vector<long long> temps(N);
    long long somme = 0;
    for (int i = 0; i < N; ++i)
    {
        std::cin >> temps[i];
        somme += temps[i];
    }

    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());

    long long moyenne = somme / N;
    long long mediane = tries[(N - 1) / 2];
    long long maximum = tries.back();

    long long horsBudget = 0;
    for (long long t : temps)
    {
        if (t > B)
        {
            ++horsBudget;
        }
    }
    long long pourMille = horsBudget * 1000 / N;

    std::cout << "MOYENNE " << moyenne << "\n";
    std::cout << "MEDIANE " << mediane << "\n";
    std::cout << "MAX " << maximum << "\n";
    std::cout << "HORS_BUDGET " << horsBudget << "\n";
    std::cout << "POUR_MILLE " << pourMille << "\n";

    if (L > 0)
    {
        long long minimum = tries.front();
        long long debut = (minimum / L) * L;
        std::size_t nbClasses = static_cast<std::size_t>((maximum - debut) / L) + 1;
        std::vector<int> comptes(nbClasses, 0);

        for (long long t : temps)
        {
            ++comptes[static_cast<std::size_t>((t - debut) / L)];
        }

        for (std::size_t c = 0; c < nbClasses; ++c)
        {
            std::cout << "HISTO " << debut + static_cast<long long>(c) * L
                      << " " << comptes[c] << "\n";
        }
    }

    int meilleure = 0;
    int debutMeilleure = 0;
    int courante = 0;
    for (int i = 0; i < N; ++i)
    {
        if (temps[i] > B)
        {
            ++courante;
            if (courante > meilleure)
            {
                meilleure = courante;
                debutMeilleure = i + 2 - courante;
            }
        }
        else
        {
            courante = 0;
        }
    }

    if (meilleure == 0)
    {
        std::cout << "SERIE 0\n";
    }
    else
    {
        std::cout << "SERIE " << meilleure << " DEBUT " << debutMeilleure << "\n";
    }
    return 0;
}
