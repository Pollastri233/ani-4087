#include <iostream>
#include <string>

int main()
{
    // Avant et droite de la tete, au sol, selon le lacet k.
    const int avantX[4] = {0, -1, 0, 1};
    const int avantZ[4] = {-1, 0, 1, 0};
    const int droiteX[4] = {1, 0, -1, 0};
    const int droiteZ[4] = {0, -1, 0, 1};

    long long v = 0;
    int t = 0;
    std::cin >> v >> t;

    // Decalage du monde : la pose de la tete n'est jamais modifiee.
    long long decalageX = 0;
    long long decalageZ = 0;
    int diagonales = 0;

    for (int i = 1; i <= t; ++i) {
        int k = 0;
        int n = 0;
        std::cin >> k >> n;

        bool droiteTenue = false;
        bool gaucheTenue = false;
        bool hautTenu = false;
        bool basTenu = false;
        for (int j = 0; j < n; ++j) {
            std::string c;
            std::cin >> c;
            if (c == "F_DROITE") {
                droiteTenue = true;
            } else if (c == "F_GAUCHE") {
                gaucheTenue = true;
            } else if (c == "F_HAUT") {
                hautTenu = true;
            } else if (c == "F_BAS") {
                basTenu = true;
            }
        }

        int x = (droiteTenue ? 1 : 0) - (gaucheTenue ? 1 : 0);
        int y = (hautTenu ? 1 : 0) - (basTenu ? 1 : 0);

        int q = ((k % 4) + 4) % 4;
        decalageX += v * (y * avantX[q] + x * droiteX[q]);
        decalageZ += v * (y * avantZ[q] + x * droiteZ[q]);

        if (x != 0 && y != 0) {
            ++diagonales;
        }

        std::cout << i << " " << x << "," << y << " " << decalageX << " " << decalageZ << "\n";
    }

    std::cout << "DECALAGE " << decalageX << " " << decalageZ << "\n";
    std::cout << "DIAGONALES " << diagonales << "\n";
    return 0;
}
