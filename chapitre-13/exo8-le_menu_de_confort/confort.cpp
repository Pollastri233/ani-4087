#include <iostream>
#include <string>
#include <vector>

static bool entier_entre(const std::string& s, long long bas, long long haut)
{
    if (s.empty() || s.size() > 9)
    {
        return false;
    }
    long long n = 0;
    for (char c : s)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
        n = n * 10 + (c - '0');
    }
    return n >= bas && n <= haut;
}

static bool valeur_permise(int cle, const std::string& v)
{
    switch (cle)
    {
    case 0:
        return v == "teleportation" || v == "continu";
    case 1:
        return v == "crans" || v == "continue";
    case 2:
        return entier_entre(v, 15, 90);
    case 3:
        return v == "aucun" || v == "leger" || v == "modere" || v == "fort";
    default:
        return entier_entre(v, 1000, 3000);
    }
}

int main()
{
    const std::string noms[5] = {"deplacement", "rotation", "angle", "vignettage", "vitesse"};
    std::string valeurs[5] = {"teleportation", "crans", "30", "modere", "2500"};
    bool choisi[5] = {false, false, false, false, false};

    std::vector<std::string> refuses;
    std::vector<std::string> inconnues;

    int n = 0;
    std::cin >> n;
    for (int i = 0; i < n; ++i)
    {
        std::string cle;
        std::string valeur;
        std::cin >> cle >> valeur;

        int idx = -1;
        for (int k = 0; k < 5; ++k)
        {
            if (cle == noms[k])
            {
                idx = k;
            }
        }

        if (idx < 0)
        {
            inconnues.push_back(cle);
        }
        else if (valeur_permise(idx, valeur))
        {
            valeurs[idx] = valeur;
            choisi[idx] = true;
        }
        else
        {
            refuses.push_back(cle);
        }
    }

    for (int k = 0; k < 5; ++k)
    {
        std::cout << noms[k] << ' ' << valeurs[k] << ' ' << (choisi[k] ? "CHOISI" : "DEFAUT") << '\n';
    }
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";

    std::cout << "REFUSES";
    if (refuses.empty())
    {
        std::cout << " AUCUN";
    }
    for (const std::string& r : refuses)
    {
        std::cout << ' ' << r;
    }
    std::cout << '\n';

    std::cout << "INCONNUES";
    if (inconnues.empty())
    {
        std::cout << " AUCUNE";
    }
    for (const std::string& u : inconnues)
    {
        std::cout << ' ' << u;
    }
    std::cout << '\n';
    return 0;
}