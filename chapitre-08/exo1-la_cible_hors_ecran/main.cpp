#include <iostream>
#include <string>
#include <vector>

struct Cible {
    long long w;
    long long h;
};

int main()
{
    long long largeur = 0;
    long long hauteur = 0;
    int f = 1;
    int n = 0;
    std::cin >> largeur >> hauteur >> f >> n;

    bool offscreen = false;
    std::vector<Cible> cibles;
    int vers = 0;
    long long zoneW = largeur;
    long long zoneH = hauteur;
    std::vector<bool> pris(static_cast<size_t>(f), false);
    int images = 0;
    int numero = 0;
    bool bloque = false;

    for (int i = 0; i < n && !bloque; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "allume") {
            std::string nom;
            std::cin >> nom;
            if (nom == "OFFSCREEN") {
                offscreen = true;
            }
        } else if (ordre == "cible") {
            long long w = 0;
            long long h = 0;
            std::cin >> w >> h;
            if (!offscreen) {
                std::cout << "CIBLE NULLE\n";
            } else {
                cibles.push_back({w, h});
                std::cout << "CIBLE " << cibles.size() << " " << w << " " << h << "\n";
            }
        } else if (ordre == "vers") {
            int k = 0;
            std::cin >> k;
            if (k == 0 || (k > 0 && k <= static_cast<int>(cibles.size()))) {
                vers = k;
            } else {
                std::cout << "VERS REFUSE\n";
            }
        } else if (ordre == "taille") {
            std::cin >> zoneW >> zoneH;
        } else if (ordre == "image") {
            ++numero;
            size_t tampon = static_cast<size_t>((numero - 1) % f);
            if (pris[tampon]) {
                std::cout << "BLOQUE " << numero << "\n";
                bloque = true;
            } else {
                ++images;
                if (vers == 0) {
                    std::cout << "IMAGE " << numero << " FENETRE\n";
                } else {
                    std::cout << "IMAGE " << numero << " CIBLE " << vers << "\n";
                    const Cible& c = cibles[static_cast<size_t>(vers - 1)];
                    if (zoneW > c.w || zoneH > c.h) {
                        pris[tampon] = true;
                    }
                }
            }
        }
    }

    std::cout << "IMAGES " << images << "\n";
    std::cout << "ETAT " << (bloque ? "BLOQUE" : "LIBRE") << "\n";
    return 0;
}
