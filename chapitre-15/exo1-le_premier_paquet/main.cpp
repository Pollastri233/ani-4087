#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

// Recompose un entier de 32 bits : poids fort en premier (big-endian)
std::uint32_t lireEntier(const std::vector<std::uint8_t>& octets, std::size_t debut)
{
    std::uint32_t valeur = 0;
    for (std::size_t i = 0; i < 4; ++i)
    {
        valeur = (valeur << 8) | octets[debut + i];
    }
    return valeur;
}

int main()
{
    std::uint32_t moi = 0;
    int nombrePaquets = 0;
    std::cin >> moi >> nombrePaquets;

    int recus = 0;
    int soi = 0;
    int invalides = 0;

    for (int i = 1; i <= nombrePaquets; ++i)
    {
        int taille = 0;
        std::cin >> taille;

        // On lit toujours tous les octets, meme si le paquet est invalide
        std::vector<std::uint8_t> octets;
        for (int j = 0; j < taille; ++j)
        {
            std::string hexa;
            std::cin >> hexa;
            octets.push_back(static_cast<std::uint8_t>(std::stoul(hexa, nullptr, 16)));
        }

        if (taille != 8)
        {
            std::cout << i << " INVALIDE\n";
            ++invalides;
            continue;
        }

        const std::uint32_t id = lireEntier(octets, 0);
        const std::uint32_t compteur = lireEntier(octets, 4);

        if (id == moi)
        {
            std::cout << i << " SOI\n";
            ++soi;
        }
        else
        {
            std::cout << i << ' ' << id << ' ' << compteur << '\n';
            ++recus;
        }
    }

    std::cout << "RECUS " << recus << " SOI " << soi << " INVALIDES " << invalides << '\n';
    return 0;
}
