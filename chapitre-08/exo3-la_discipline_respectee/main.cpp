#include <iostream>
#include <string>

int main()
{
    int n = 0;
    int nbOrdres = 0;
    std::cin >> n >> nbOrdres;

    int prochaine = 0;
    bool empruntee = false;
    bool dessinee = false;
    bool rendue = false;
    bool derniereVide = false;
    int soumises = 0;
    int refus = 0;
    int horsEmprunt = 0;

    for (int i = 0; i < nbOrdres; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "acquire") {
            if (empruntee) {
                std::cout << "ACQUIRE REFUSE\n";
                ++refus;
            } else {
                empruntee = true;
                dessinee = false;
                std::cout << "ACQUIRE " << prochaine << "\n";
            }
        } else if (ordre == "draw") {
            if (empruntee) {
                dessinee = true;
                std::cout << "DRAW " << prochaine << "\n";
            } else {
                std::cout << "DRAW HORS EMPRUNT\n";
                ++horsEmprunt;
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE REFUSE\n";
                ++refus;
            } else {
                derniereVide = !dessinee;
                prochaine = (prochaine + 1) % n;
                empruntee = false;
                rendue = true;
                std::cout << "RELEASE OK\n";
            }
        } else if (ordre == "submit") {
            if (empruntee) {
                std::cout << "SUBMIT REFUSE EMPRUNTEE\n";
                ++refus;
            } else if (!rendue) {
                std::cout << "SUBMIT REFUSE RIEN\n";
                ++refus;
            } else {
                int j = (prochaine + n - 1) % n;
                std::cout << "SUBMIT " << j << (derniereVide ? " VIDE" : "") << "\n";
                rendue = false;
                ++soumises;
            }
        }
    }

    std::cout << "SOUMISES " << soumises << "\n";
    std::cout << "REFUS " << refus << "\n";
    std::cout << "HORS EMPRUNT " << horsEmprunt << "\n";
    return 0;
}
