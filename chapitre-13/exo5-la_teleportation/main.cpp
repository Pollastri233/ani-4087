#include <iostream>

int main()
{
    long long l = 0;
    long long px = 0;
    long long pz = 0;
    long long n = 0;
    if (!(std::cin >> l >> px >> pz >> n)) {
        return 0;
    }

    bool tenue = false;
    bool valide = false;
    long long cibleX = 0;
    long long cibleZ = 0;
    long long sauts = 0;

    for (long long i = 1; i <= n; ++i) {
        long long g = 0, ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
        if (!(std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz)) {
            break;
        }

        if (g == 1) {
            tenue = true;
            valide = false;
            if (dy < 0) {
                const long long x = ox + dx * oy / (-dy);
                const long long z = oz + dz * oy / (-dy);
                if (x >= -l && x <= l && z >= -l && z <= l) {
                    valide = true;
                    cibleX = x;
                    cibleZ = z;
                }
            }
            if (valide) {
                std::cout << i << " VISE " << cibleX << " " << cibleZ << "\n";
            } else {
                std::cout << i << " VISE HORS\n";
            }
        } else {
            if (tenue) {
                if (valide) {
                    px = cibleX;
                    pz = cibleZ;
                    ++sauts;
                    std::cout << i << " SAUT " << px << " " << pz << "\n";
                } else {
                    std::cout << i << " ANNULE\n";
                }
            }
            tenue = false;
            valide = false;
        }
    }

    std::cout << "POSITION " << px << " " << pz << "\n";
    std::cout << "SAUTS " << sauts << "\n";
    return 0;
}