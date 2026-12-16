#include <iostream>
#include <string>

int main()
{
    int n = 0;
    std::cin >> n;

    int bonnes = 0;
    int longues = 0;
    int muettes = 0;
    long long temps = 0;

    for (int i = 1; i <= n; ++i) {
        long long a = 0;
        long long d = 0;
        long long f = 0;
        std::cin >> a >> d >> f;

        long long amplitude = a;
        if (amplitude < 0) {
            amplitude = 0;
        }
        if (amplitude > 100) {
            amplitude = 100;
        }

        std::string duree = "MIN";
        if (d > 0) {
            duree = std::to_string(d);
            temps += d;
        }

        std::string frequence = "DEFAUT";
        if (f > 0) {
            frequence = std::to_string(f);
        }

        std::string verdict;
        if (amplitude == 0) {
            verdict = "MUETTE";
            ++muettes;
        } else if (d < 50) {
            verdict = "BREVE";
        } else if (d <= 200) {
            verdict = "BONNE";
            ++bonnes;
        } else {
            verdict = "LONGUE";
            ++longues;
        }

        std::cout << i << " " << amplitude << " " << duree << " " << frequence << " " << verdict << "\n";
    }

    std::cout << "BONNES " << bonnes << "\n";
    std::cout << "LONGUES " << longues << "\n";
    std::cout << "MUETTES " << muettes << "\n";
    std::cout << "TEMPS " << temps << "\n";
    return 0;
}
