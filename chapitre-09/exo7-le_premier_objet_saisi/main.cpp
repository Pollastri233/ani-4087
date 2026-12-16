#include <iostream>
#include <utility>
#include <vector>

struct Pose {
    long long x;
    long long y;
    int k;
};

static std::pair<long long, long long> tourne(long long u, long long v, int k)
{
    switch (k % 4) {
    case 1:
        return {-v, u};
    case 2:
        return {-u, -v};
    case 3:
        return {v, -u};
    default:
        return {u, v};
    }
}

static Pose compose(const Pose& a, const Pose& b)
{
    std::pair<long long, long long> r = tourne(b.x, b.y, a.k);
    Pose p;
    p.x = a.x + r.first;
    p.y = a.y + r.second;
    p.k = (a.k + b.k) % 4;
    return p;
}

static Pose inverse(const Pose& a)
{
    int kp = (4 - a.k) % 4;
    std::pair<long long, long long> r = tourne(-a.x, -a.y, kp);
    Pose p;
    p.x = r.first;
    p.y = r.second;
    p.k = kp;
    return p;
}

int main()
{
    int m = 0;
    int t = 0;
    std::cin >> m >> t;

    std::vector<Pose> objets(static_cast<size_t>(m));
    for (Pose& o : objets) {
        std::cin >> o.x >> o.y >> o.k;
    }

    int tenu = -1;
    Pose attache = {0, 0, 0};
    int precedent = 0;
    int saisies = 0;
    int ratees = 0;

    for (int i = 1; i <= t; ++i) {
        Pose paume = {0, 0, 0};
        int b = 0;
        std::cin >> paume.x >> paume.y >> paume.k >> b;

        bool rate = false;

        if (b == 1 && precedent == 0) {
            int meilleur = -1;
            long long meilleureDistance = 0;
            for (int j = 0; j < m; ++j) {
                long long dx = objets[static_cast<size_t>(j)].x - paume.x;
                long long dy = objets[static_cast<size_t>(j)].y - paume.y;
                long long d = dx * dx + dy * dy;
                if (d <= 22500 && (meilleur == -1 || d < meilleureDistance)) {
                    meilleur = j;
                    meilleureDistance = d;
                }
            }
            if (meilleur >= 0) {
                tenu = meilleur;
                attache = compose(inverse(paume), objets[static_cast<size_t>(meilleur)]);
                ++saisies;
            } else {
                rate = true;
                ++ratees;
            }
        } else if (b == 0 && precedent == 1) {
            tenu = -1;
        }

        if (rate) {
            std::cout << i << " RATE\n";
        } else if (tenu >= 0) {
            objets[static_cast<size_t>(tenu)] = compose(paume, attache);
            const Pose& o = objets[static_cast<size_t>(tenu)];
            std::cout << i << " TIENT " << (tenu + 1) << " " << o.x << " " << o.y << " " << o.k << "\n";
        } else {
            std::cout << i << " LIBRE\n";
        }
        precedent = b;
    }

    std::cout << "SAISIES " << saisies << "\n";
    std::cout << "RATEES " << ratees << "\n";
    for (int j = 0; j < m; ++j) {
        const Pose& o = objets[static_cast<size_t>(j)];
        std::cout << "OBJET " << (j + 1) << " " << o.x << " " << o.y << " " << o.k << "\n";
    }
    return 0;
}
