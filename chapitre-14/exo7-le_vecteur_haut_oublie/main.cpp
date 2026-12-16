#include <iostream>

int main() {
    int n = 0;
    std::cin >> n;
    int incomplets = 0;

    for (int i = 1; i <= n; ++i) {
        long long fx = 0, fy = 0, fz = 0;
        long long ux = 0, uy = 0, uz = 0;
        long long sx = 0, sy = 0, sz = 0;
        std::cin >> fx >> fy >> fz >> ux >> uy >> uz >> sx >> sy >> sz;

        // Droite = avant x haut (l'ordre compte)
        long long rx = fy * uz - fz * uy;
        long long ry = fz * ux - fx * uz;
        long long rz = fx * uy - fy * ux;

        bool droiteNulle = (rx == 0 && ry == 0 && rz == 0);
        bool hautNul = (ux == 0 && uy == 0 && uz == 0);

        const char* cote = "SANS_DROITE";
        if (!droiteNulle) {
            long long R = sx * rx + sy * ry + sz * rz;
            cote = (R > 0) ? "DROITE" : (R < 0) ? "GAUCHE" : "MILIEU";
        }

        const char* haut = "INCONNU";
        if (!hautNul) {
            long long U = sx * ux + sy * uy + sz * uz;
            haut = (U > 0) ? "DESSUS" : (U < 0) ? "DESSOUS" : "NIVEAU";
        }

        long long F = sx * fx + sy * fy + sz * fz;
        const char* avant = (F > 0) ? "DEVANT" : (F < 0) ? "DERRIERE" : "TRAVERS";

        if (droiteNulle || hautNul) {
            ++incomplets;          // compte une seule fois
        }

        std::cout << i << ' ' << cote << ' ' << haut << ' ' << avant << '\n';
    }

    std::cout << "INCOMPLETS " << incomplets << " SUR " << n << '\n';
    return 0;
}