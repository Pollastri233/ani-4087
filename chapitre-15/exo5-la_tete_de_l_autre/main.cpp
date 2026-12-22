#include <cmath>
#include <iostream>
#include <string>

struct Vec3
{
    double x, y, z;
};

struct Quat
{
    double x, y, z, w;
};

Vec3 vectoriel(const Vec3& p, const Vec3& q)
{
    return {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
}

// v' = v + 2w (u x v) + 2 (u x (u x v))
Vec3 tourner(const Vec3& v, const Quat& q)
{
    const Vec3 u{q.x, q.y, q.z};
    const Vec3 c1 = vectoriel(u, v);
    const Vec3 c2 = vectoriel(u, c1);
    return {v.x + 2 * q.w * c1.x + 2 * c2.x,
            v.y + 2 * q.w * c1.y + 2 * c2.y,
            v.z + 2 * q.w * c1.z + 2 * c2.z};
}

struct Milli
{
    long long x, y, z;
};

Milli enMilliemes(const Vec3& v)
{
    return {std::llround(v.x * 1000), std::llround(v.y * 1000), std::llround(v.z * 1000)};
}

bool egaux(const Milli& a, const Milli& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

void afficher(const Milli& v)
{
    std::cout << ' ' << v.x << ' ' << v.y << ' ' << v.z;
}

int main()
{
    std::string ordre;
    int n = 0;
    std::cin >> ordre >> n;

    const double pi = std::acos(-1.0);
    const Vec3 avantRepos{0, 0, -1};
    const Vec3 hautRepos{0, 1, 0};
    int erreurs = 0;

    for (int i = 1; i <= n; ++i)
    {
        int a = 0;
        int b = 0;
        std::cin >> a >> b;

        // Demi-angles en radians
        const double ha = a * pi / 180.0 / 2.0;
        const double hb = b * pi / 180.0 / 2.0;

        const Quat envoye{std::cos(ha) * std::sin(hb),
                          std::sin(ha) * std::cos(hb),
                          -std::sin(ha) * std::sin(hb),
                          std::cos(ha) * std::cos(hb)};

        // En WXYZ, le premier nombre recu est pris pour w
        Quat recu = envoye;
        if (ordre == "WXYZ")
        {
            recu = {envoye.y, envoye.z, envoye.w, envoye.x};
        }

        const Milli avantE = enMilliemes(tourner(avantRepos, envoye));
        const Milli hautE = enMilliemes(tourner(hautRepos, envoye));
        const Milli avantR = enMilliemes(tourner(avantRepos, recu));
        const Milli hautR = enMilliemes(tourner(hautRepos, recu));

        std::string verdict = "JUSTE";
        if (!egaux(avantE, avantR))
        {
            verdict = "FAUX";
        }
        else if (!egaux(hautE, hautR))
        {
            verdict = "RENVERSE";
        }
        if (verdict != "JUSTE")
        {
            ++erreurs;
        }

        std::cout << i << " ENVOYE";
        afficher(avantE);
        afficher(hautE);
        std::cout << '\n' << i << " RECU";
        afficher(avantR);
        afficher(hautR);
        std::cout << ' ' << verdict << '\n';
    }

    std::cout << "ERREURS " << erreurs << " SUR " << n << '\n';
    return 0;
}
