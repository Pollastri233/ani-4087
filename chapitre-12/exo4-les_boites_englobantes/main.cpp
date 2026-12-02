#include <iostream>
#include <vector>

struct Vue {
    long long cx;
    long long cz;
    long long k;
};

struct Objet {
    long long x;
    long long z;
    long long hx;
    long long hz;
};

static void tourner(long long x, long long z, long long k,
                    long long& rx, long long& rz)
{
    switch (k % 4) {
    case 0: rx = x;  rz = z;  break;
    case 1: rx = z;  rz = -x; break;
    case 2: rx = -x; rz = -z; break;
    default: rx = -z; rz = x; break;
    }
}

// Boite [x0,x1] x [z0,z1] dans l'espace du monde, vue depuis la camera.
static bool elimine(long long x0, long long x1, long long z0, long long z1,
                    const Vue& v, long long fond)
{
    const long long xs[4] = {x0, x0, x1, x1};
    const long long zs[4] = {z0, z1, z0, z1};
    int droite = 0;
    int gauche = 0;
    int loin = 0;
    for (int i = 0; i < 4; ++i) {
        long long rx = 0;
        long long rz = 0;
        tourner(xs[i] - v.cx, zs[i] - v.cz, v.k, rx, rz);
        if (rx + rz > 0) {
            ++droite;
        }
        if (rz - rx > 0) {
            ++gauche;
        }
        if (rz < -fond) {
            ++loin;
        }
    }
    return droite == 4 || gauche == 4 || loin == 4;
}

int main()
{
    long long f = 0;
    long long nbVues = 0;
    if (!(std::cin >> f >> nbVues) || nbVues <= 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    std::vector<Vue> vues;
    for (long long i = 0; i < nbVues; ++i) {
        Vue v = {0, 0, 0};
        if (!(std::cin >> v.cx >> v.cz >> v.k)) {
            break;
        }
        vues.push_back(v);
    }

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }
    std::vector<Objet> objets;
    for (long long i = 0; i < n; ++i) {
        Objet o = {0, 0, 0, 0};
        if (!(std::cin >> o.x >> o.z >> o.hx >> o.hz)) {
            break;
        }
        objets.push_back(o);
    }

    for (std::vector<Vue>::size_type j = 0; j < vues.size(); ++j) {
        long long elimJuste = 0;
        long long elimOubli = 0;
        for (std::vector<Objet>::size_type i = 0; i < objets.size(); ++i) {
            const Objet& o = objets[i];
            if (elimine(o.x - o.hx, o.x + o.hx, o.z - o.hz, o.z + o.hz,
                        vues[j], f)) {
                ++elimJuste;
            }
            if (elimine(-o.hx, o.hx, -o.hz, o.hz, vues[j], f)) {
                ++elimOubli;
            }
        }
        const long long total = static_cast<long long>(objets.size());
        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << elimJuste
                  << " DESSINES " << (total - elimJuste) << "\n";
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << elimOubli
                  << " DESSINES " << (total - elimOubli) << "\n";
    }
    return 0;
}