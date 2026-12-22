#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>

struct Type
{
    std::int64_t taille;
    std::int64_t alignement;
};

Type decrire(const std::string& nom)
{
    if (nom == "U8" || nom == "BOOL") return {1, 1};
    if (nom == "U16") return {2, 2};
    if (nom == "U32" || nom == "F32") return {4, 4};
    if (nom == "F64") return {8, 8};
    if (nom == "VEC3") return {12, 4};
    if (nom == "QUAT") return {16, 4};
    return {28, 4}; // POSE
}

// Premier multiple de alignement superieur ou egal a position
std::int64_t aligner(std::int64_t position, std::int64_t alignement)
{
    return (position + alignement - 1) / alignement * alignement;
}

int main()
{
    int k = 0;
    std::cin >> k;

    std::int64_t fin = 0;
    std::int64_t brut = 0;
    std::int64_t plusGrand = 1;

    for (int i = 1; i <= k; ++i)
    {
        std::string nom;
        std::cin >> nom;
        const Type type = decrire(nom);
        const std::int64_t decalage = aligner(fin, type.alignement);

        std::cout << i << ' ' << nom << ' ' << decalage << '\n';

        fin = decalage + type.taille;
        brut += type.taille;
        plusGrand = std::max(plusGrand, type.alignement);
    }

    const std::int64_t structure = aligner(fin, plusGrand);

    std::cout << "BRUT " << brut << '\n';
    std::cout << "STRUCTURE " << structure << '\n';
    std::cout << "DATAGRAMME " << structure + 28 << '\n';

    int l = 0;
    std::cin >> l;

    for (int i = 0; i < l; ++i)
    {
        std::int64_t personnes = 0;
        std::int64_t cadence = 0;
        std::cin >> personnes >> cadence;

        const std::int64_t octets = structure * personnes * cadence;
        const std::int64_t dixiemes = (octets * 10 + 512) / 1024;

        std::cout << personnes << ' ' << cadence << ' ' << octets << ' '
                  << dixiemes / 10 << '.' << dixiemes % 10 << '\n';
    }

    return 0;
}
