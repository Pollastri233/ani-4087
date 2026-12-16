#include <iostream>
#include <string>

int main()
{
    int n = 0;
    unsigned long long v = 0;
    int nbOrdres = 0;
    std::cin >> n >> v >> nbOrdres;

    unsigned long long variables[26];
    for (int i = 0; i < 26; ++i) {
        variables[i] = v;
    }

    int prochaine = 0;
    bool empruntee = false;

    for (int i = 0; i < nbOrdres; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "acquire") {
            std::string x;
            std::cin >> x;
            int idx = x[0] - 'a';
            if (empruntee) {
                std::cout << "ACQUIRE FAUX " << x << " " << variables[idx] << "\n";
            } else {
                variables[idx] = static_cast<unsigned long long>(prochaine);
                empruntee = true;
                std::cout << "ACQUIRE VRAI " << x << " " << variables[idx] << "\n";
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE FAUX\n";
            } else {
                prochaine = (prochaine + 1) % n;
                empruntee = false;
                std::cout << "RELEASE VRAI\n";
            }
        } else if (ordre == "last") {
            std::cout << "LAST " << (prochaine + n - 1) % n << "\n";
        }
    }

    std::cout << "EMPRUNTEE " << (empruntee ? "OUI" : "NON") << "\n";
    std::cout << "PROCHAINE " << prochaine << "\n";
    return 0;
}
