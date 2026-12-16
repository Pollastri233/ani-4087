#include <cstdlib>
#include <iostream>

struct Point {
    long long x;
    long long z;
};

// Lacet ramene entre 0 et 3 (reste positif)
int quart(long long k) {
    return static_cast<int>(((k % 4) + 4) % 4);
}

// Decalage local (a, b) tourne de k quarts de tour
Point tourner(Point p, int k) {
    if (k == 1) {
        return {p.z, -p.x};
    }
    if (k == 2) {
        return {-p.x, -p.z};
    }
    if (k == 3) {
        return {-p.z, p.x};
    }
    return p;
}

int main() {
    Point monde{}, corps{}, tete{}, main_{};
    std::cin >> monde.x >> monde.z >> corps.x >> corps.z
             >> tete.x >> tete.z >> main_.x >> main_.z;

    int n = 0;
    std::cin >> n;

    const Point avants[4] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    const Point droites[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    const char* noms[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
    int vus[4] = {0, 0, 0, 0};

    for (int t = 1; t <= n; ++t) {
        long long hx = 0, hz = 0, hk = 0, px = 0, pz = 0, pk = 0;
        std::cin >> hx >> hz >> hk >> px >> pz >> pk;

        int k = quart(hk);
        Point m = tourner(main_, quart(pk));       // tourne avec la main
        Point h = tourner(tete, k);                // tourne avec la tete

        const Point places[4] = {
            monde,
            {hx + corps.x, hz + corps.z},          // suit la position, jamais le lacet
            {px + m.x, pz + m.z},
            {hx + h.x, hz + h.z}
        };

        for (int i = 0; i < 4; ++i) {
            long long vx = places[i].x - hx;
            long long vz = places[i].z - hz;
            long long F = vx * avants[k].x + vz * avants[k].z;
            long long G = vx * droites[k].x + vz * droites[k].z;
            bool vu = F > 0 && std::llabs(G) <= F;
            if (vu) {
                ++vus[i];
            }
            std::cout << t << ' ' << noms[i] << ' ' << places[i].x << ' '
                      << places[i].z << ' ' << (vu ? "VU" : "HORS") << '\n';
        }
    }

    std::cout << "VU MONDE " << vus[0] << " CORPS " << vus[1]
              << " MAIN " << vus[2] << " TETE " << vus[3] << '\n';
    return 0;
}