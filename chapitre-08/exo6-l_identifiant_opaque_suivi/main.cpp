#include <cstdint>
#include <iostream>
#include <set>
#include <string>
#include <vector>

int main()
{
    int n = 0;
    int nbOrdres = 0;
    std::cin >> n >> nbOrdres;

    std::vector<std::uint64_t> emplacements(static_cast<size_t>(n), 0);
    std::set<std::uint64_t> textures;
    int mortes = 0;
    int larges = 0;

    for (int k = 0; k < nbOrdres; ++k) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cree") {
            std::uint64_t h = 0;
            std::cin >> h;
            textures.insert(h);
        } else if (ordre == "detruit") {
            std::uint64_t h = 0;
            std::cin >> h;
            textures.erase(h);
        } else if (ordre == "set") {
            std::uint64_t i = 0;
            std::uint64_t h = 0;
            std::cin >> i >> h;
            if (i >= static_cast<std::uint64_t>(n)) {
                std::cout << "SET IGNORE " << i << "\n";
            } else {
                emplacements[static_cast<size_t>(i)] = h;
                if (h > 4294967295ULL) {
                    ++larges;
                }
            }
        } else if (ordre == "get") {
            std::uint64_t i = 0;
            std::cin >> i;
            std::uint64_t h = 0;
            if (i < static_cast<std::uint64_t>(n)) {
                h = emplacements[static_cast<size_t>(i)];
            }
            if (h == 0) {
                std::cout << "GET " << i << " 0 VIDE\n";
            } else if (textures.count(h) > 0) {
                std::cout << "GET " << i << " " << h << " VIVANTE\n";
            } else {
                std::cout << "GET " << i << " " << h << " MORTE\n";
                ++mortes;
            }
        }
    }

    std::cout << "MORTES " << mortes << "\n";
    std::cout << "LARGES " << larges << "\n";
    return 0;
}
