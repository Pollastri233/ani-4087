#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main()
{
    long long moi = 0;
    std::string mode;
    long long ex = 0, ey = 0, ez = 0;
    std::cin >> moi >> mode >> ex >> ey >> ez;

    std::size_t c = 0;
    std::cin >> c;
    std::vector<std::string> couleurs(c);
    for (std::string& couleur : couleurs)
    {
        std::cin >> couleur;
    }

    int n = 0;
    std::cin >> n;

    // Avant et droite (en x, z) selon le lacet en quarts de tour
    const int avantX[4] = {0, -1, 0, 1};
    const int avantZ[4] = {-1, 0, 1, 0};
    const int droiteX[4] = {1, 0, -1, 0};
    const int droiteZ[4] = {0, -1, 0, 1};

    std::map<long long, std::size_t> rangs;
    int dessines = 0;
    bool uni = false;

    for (int i = 0; i < n; ++i)
    {
        long long id = 0, hx = 0, hy = 0, hz = 0, lacet = 0;
        std::cin >> id >> hx >> hy >> hz >> lacet;

        if (mode == "FILTRE" && id == moi)
        {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        // Nouveau rang seulement a la premiere apparition
        if (rangs.count(id) == 0)
        {
            const std::size_t suivant = rangs.size();
            rangs[id] = suivant;
        }

        const long long k = (lacet % 4 + 4) % 4;

        std::cout << id << " COULEUR " << couleurs[rangs[id] % c] << " REGARD "
                  << hx + 100 * avantX[k] << ' ' << hy << ' ' << hz + 100 * avantZ[k] << '\n';
        ++dessines;

        const long long vx = ex - hx;
        const long long vy = ey - hy;
        const long long vz = ez - hz;
        const long long g = vx * droiteX[k] + vz * droiteZ[k];
        const long long f = vx * avantX[k] + vz * avantZ[k];

        if (std::llabs(g) < 90 && std::llabs(vy) < 110 && std::llabs(f) < 100)
        {
            uni = true;
        }
    }

    std::cout << "DESSINES " << dessines << " CUBES " << 3 * dessines << '\n';
    std::cout << "ECRAN " << (uni ? "UNI" : "NORMAL") << '\n';
    return 0;
}
