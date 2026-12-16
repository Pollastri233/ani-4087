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
    int appuis = 0;
    int relaches = 0;
    int fauxRelaches = 0;
    int tenues = 0;

    for (int i = 0; i < t && i < static_cast<int>(signes.size()); ++i) {
        char s = signes[static_cast<size_t>(i)];
        int active = (s == 'x') ? 0 : 1;
        int current = (s == '1') ? 1 : 0;
        int changed = (current != precedent) ? 1 : 0;

        if (current == 1 && changed == 1) {
            ++appuis;
        }
        if (current == 0 && changed == 1) {
            ++relaches;
            if (active == 0) {
                ++fauxRelaches;
            }
        }
        if (current == 1) {
            ++tenues;
        }

        std::cout << (i + 1) << " " << current << " " << changed << " " << active << "\n";
        precedent = current;
    }

    std::cout << "APPUIS " << appuis << "\n";
    std::cout << "RELACHES " << relaches << "\n";
    std::cout << "FAUX RELACHES " << fauxRelaches << "\n";
    std::cout << "TENUES " << tenues << "\n";
    return 0;
}
