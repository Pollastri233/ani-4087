#include <iostream>
#include <string>
#include <vector>

int main()
{
    int n = 0;
    int t = 0;
    long long x0 = 0;
    long long v = 0;
    std::cin >> n >> t >> x0 >> v;

    std::string modes;
    if (t > 0) {
        std::cin >> modes;
    }

    // Chaque emplacement garde le numero de la derniere trame peinte dedans.
    std::vector<int> emplacements(static_cast<size_t>(n), 0);
    int prochaine = 0;

    bool aPrecedent = false;
    long long positionPrecedente = 0;
    bool aSaut = false;
    long long sautMin = 0;
    long long sautMax = 0;

    for (int i = 1; i <= t; ++i) {
        char mode = 'A';
        if (static_cast<size_t>(i - 1) < modes.size()) {
            mode = modes[static_cast<size_t>(i - 1)];
        }

        // Emprunt de la prochaine image : on y peint la trame i.
        int emprunte = prochaine;
        emplacements[static_cast<size_t>(emprunte)] = i;

        int indexSoumis = emprunte;
        if (mode == 'P') {
            // Lu avant la liberation.
            indexSoumis = (prochaine + n - 1) % n;
        }

        // Liberation de l'image.
        prochaine = (prochaine + 1) % n;

        if (mode == 'D') {
            // Lu apres la liberation.
            indexSoumis = (prochaine + n - 1) % n;
        }

        int f = emplacements[static_cast<size_t>(indexSoumis)];
        if (f == 0) {
            std::cout << i << " NOIR -\n";
            aPrecedent = false;
        } else {
            long long position = x0 + v * f;
            if (!aPrecedent) {
                std::cout << i << " " << position << " -\n";
            } else {
                long long saut = position - positionPrecedente;
                std::cout << i << " " << position << " " << saut << "\n";
                if (!aSaut) {
                    sautMin = saut;
                    sautMax = saut;
                    aSaut = true;
                } else {
                    if (saut < sautMin) {
                        sautMin = saut;
                    }
                    if (saut > sautMax) {
                        sautMax = saut;
                    }
                }
            }
            aPrecedent = true;
            positionPrecedente = position;
        }
    }

    if (!aSaut) {
        std::cout << "SAUTS AUCUN\n";
    } else {
        std::cout << "SAUT MIN " << sautMin << "\n";
        std::cout << "SAUT MAX " << sautMax << "\n";
        std::cout << "TREMBLE " << (sautMin != sautMax ? "OUI" : "NON") << "\n";
    }
    return 0;
}
