#include <algorithm>
#include <cstdio>
#include <iostream>
#include <vector>

struct Point {
    long long x;
    long long z;
};

struct Mur {
    Point a;
    Point b;
};

static int orientation(const Point& p, const Point& q, const Point& r)
{
    long long v = (q.x - p.x) * (r.z - p.z) - (q.z - p.z) * (r.x - p.x);
    if (v > 0) {
        return 1;
    }
    if (v < 0) {
        return -1;
    }
    return 0;
}

static bool dansBoite(const Point& p, const Point& q, const Point& r)
{
    return std::min(p.x, q.x) <= r.x && r.x <= std::max(p.x, q.x)
        && std::min(p.z, q.z) <= r.z && r.z <= std::max(p.z, q.z);
}

static bool segmentsSeCoupent(const Point& p1, const Point& p2, const Point& p3, const Point& p4)
{
    int o1 = orientation(p1, p2, p3);
    int o2 = orientation(p1, p2, p4);
    int o3 = orientation(p3, p4, p1);
    int o4 = orientation(p3, p4, p2);

    if (o1 != o2 && o3 != o4) {
        return true;
    }
    if (o1 == 0 && dansBoite(p1, p2, p3)) {
        return true;
    }
    if (o2 == 0 && dansBoite(p1, p2, p4)) {
        return true;
    }
    if (o3 == 0 && dansBoite(p3, p4, p1)) {
        return true;
    }
    if (o4 == 0 && dansBoite(p3, p4, p2)) {
        return true;
    }
    return false;
}

static bool rayonBloque(const Point& auditeur, const Point& cible, const std::vector<Mur>& murs)
{
    for (const Mur& m : murs) {
        if (segmentsSeCoupent(auditeur, cible, m.a, m.b)) {
            return true;
        }
    }
    return false;
}

int main()
{
    long long e = 0;
    Point source = {0, 0};
    std::cin >> e >> source.x >> source.z;

    int w = 0;
    std::cin >> w;
    std::vector<Mur> murs;
    for (int i = 0; i < w; ++i) {
        Mur m;
        std::cin >> m.a.x >> m.a.z >> m.b.x >> m.b.z;
        murs.push_back(m);
    }

    int n = 0;
    std::cin >> n;

    Point cible1 = source;
    Point cible2 = {source.x + e, source.z};
    Point cible3 = {source.x, source.z + e};

    long long vPrecedent1 = 0;
    long long vPrecedent3 = 0;
    long long saut1 = 0;
    long long saut3 = 0;

    for (int i = 1; i <= n; ++i) {
        Point auditeur = {0, 0};
        std::cin >> auditeur.x >> auditeur.z;

        int bloque1 = rayonBloque(auditeur, cible1, murs) ? 1 : 0;
        int bloque2 = rayonBloque(auditeur, cible2, murs) ? 1 : 0;
        int bloque3 = rayonBloque(auditeur, cible3, murs) ? 1 : 0;
        int b3 = bloque1 + bloque2 + bloque3;

        long long v1 = 1000 - 700 * bloque1;
        long long c1 = 1000 - 900 * bloque1;
        long long v3 = 1000 - (1400 * b3 + 3) / 6;
        long long c3 = 1000 - 300 * b3;

        if (i > 1) {
            saut1 = std::max(saut1, std::abs(v1 - vPrecedent1));
            saut3 = std::max(saut3, std::abs(v3 - vPrecedent3));
        }
        vPrecedent1 = v1;
        vPrecedent3 = v3;

        std::printf("%d UN %d %lld %lld TROIS %d %lld %lld\n", i, bloque1, v1, c1, b3, v3, c3);
    }

    std::printf("SAUT_MAX UN %lld TROIS %lld\n", saut1, saut3);
    return 0;
}
