#include <iostream>
#include <string>

int main()
{
    int t = 0;
    std::cin >> t;

    std::string signes;
    if (t > 0) {
        std::cin >> signes;
    }

    int precedent = 0;
    bool avecTenu = false;
    bool sansTenu = false;
    bool tombe = false;
    int prisesAvec = 0;
    int prisesSans = 0;
    int chutesSans = 0;
    int coinces = 0;
    int differences = 0;

    for (int i = 0; i < t && i < static_cast<int>(signes.size()); ++i) {
        char s = signes[static_cast<size_t>(i)];
        int active = (s == 'x') ? 0 : 1;
        int current = (s == '1') ? 1 : 0;
        int changed = (current != precedent) ? 1 : 0;

        if (active == 1) {
            if (current == 1 && changed == 1) {
                avecTenu = true;
                ++prisesAvec;
            } else if (current == 0 && changed == 1) {
                avecTenu = false;
            }
        }

        if (current == 1 && changed == 1) {
            if (!tombe) {
                sansTenu = true;
                ++prisesSans;
            }
        } else if (current == 0 && changed == 1) {
            if (active == 0 && sansTenu) {
                ++chutesSans;
                tombe = true;
            }
            sansTenu = false;
        }

        if (s == '0' && avecTenu) {
            ++coinces;
        }
        if (avecTenu != sansTenu) {
            ++differences;
        }

        std::cout << (i + 1) << " " << (avecTenu ? "TENU" : "LIBRE") << " "
                  << (sansTenu ? "TENU" : "LIBRE") << "\n";
        precedent = current;
    }

    std::cout << "PRISES AVEC " << prisesAvec << "\n";
    std::cout << "PRISES SANS " << prisesSans << "\n";
    std::cout << "CHUTES SANS " << chutesSans << "\n";
    std::cout << "COINCES AVEC " << coinces << "\n";
    std::cout << "DIFFERENCES " << differences << "\n";
    return 0;
}
