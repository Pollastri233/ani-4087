#include <iostream>

int main()
{
    int t = 0;
    std::cin >> t;

    int current = 0;
    int changed = 0;
    int active = 0;
    int pPrecedent = 0;
    int appuisReels = 0;
    int saisies = 0;
    int refusees = 0;

    for (int i = 1; i <= t; ++i) {
        int p = 0;
        int s = 0;
        int f = 0;
        std::cin >> p >> s >> f;

        if (p == 1 && pPrecedent == 0) {
            ++appuisReels;
        }

        for (int j = 0; j < s; ++j) {
            if (f == 0) {
                ++refusees;
            } else {
                changed = (p != current) ? 1 : 0;
                current = p;
                active = 1;
            }
        }

        bool saisit = (current == 1 && changed == 1);
        if (saisit) {
            ++saisies;
        }

        std::cout << i << " " << current << " " << changed << " " << active << " "
                  << (saisit ? "SAISIT" : "-") << "\n";
        pPrecedent = p;
    }

    std::cout << "APPUIS REELS " << appuisReels << "\n";
    std::cout << "SAISIES " << saisies << "\n";
    std::cout << "SYNC REFUSEES " << refusees << "\n";
    return 0;
}
