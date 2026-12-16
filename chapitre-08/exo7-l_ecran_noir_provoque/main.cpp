#include <iostream>
#include <string>

int main()
{
    int n = 0;
    std::cin >> n;

    long long prochainePoignee = 101;
    long long courante = 0;
    long long index0 = 0;
    int numeroImage = 0;
    int affichees = 0;
    int noires = 0;
    int perimees = 0;

    for (int i = 0; i < n; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cible") {
            long long w = 0;
            long long h = 0;
            std::cin >> w >> h;
            courante = prochainePoignee;
            ++prochainePoignee;
            std::cout << "CIBLE " << courante << " " << w << " " << h << "\n";
        } else if (ordre == "chaine") {
            index0 = 0;
        } else if (ordre == "enregistre") {
            index0 = courante;
        } else if (ordre == "image") {
            ++numeroImage;
            if (index0 == 0) {
                std::cout << "IMAGE " << numeroImage << " NOIR\n";
                ++noires;
            } else if (index0 == courante) {
                std::cout << "IMAGE " << numeroImage << " AFFICHE " << index0 << "\n";
                ++affichees;
            } else {
                std::cout << "IMAGE " << numeroImage << " PERIMEE " << index0 << "\n";
                ++perimees;
            }
        }
    }

    std::cout << "AFFICHEES " << affichees << "\n";
    std::cout << "NOIRES " << noires << "\n";
    std::cout << "PERIMEES " << perimees << "\n";
    return 0;
}
