#include <cmath>
#include <iostream>

int main() {
    long long cx = 0, cy = 0, zp = 0, W = 0, H = 0;
    long long PX = 0, PY = 0, R = 0;
    std::cin >> cx >> cy >> zp >> W >> H >> PX >> PY >> R;

    long long touches = 0;

    for (long long i = 1; i <= R; ++i) {
        long long ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // Les trois refus, dans l'ordre
        if (oz <= zp) {
            std::cout << i << " DOS\n";
            continue;
        }
        if (dz == 0) {
            std::cout << i << " PARALLELE\n";
            continue;
        }
        if (dz > 0) {
            std::cout << i << " OPPOSE\n";
            continue;
        }

        // Intersection rayon / plan z = zp
        double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
        double x = ox + t * dx;
        double y = oy + t * dy;

        // Coordonnees sur le panneau : u vers la droite, v vers le bas
        double u = (x - (cx - W / 2.0)) / W;
        double v = ((cy + H / 2.0) - y) / H;

        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::cout << i << " HORS\n";
            continue;
        }

        long long col = static_cast<long long>(std::floor(u * PX));
        long long lig = static_cast<long long>(std::floor(v * PY));
        ++touches;
        std::cout << i << " PIXEL " << col << ' ' << lig << '\n';
    }

    std::cout << "TOUCHES " << touches << " SUR " << R << '\n';
    return 0;
}