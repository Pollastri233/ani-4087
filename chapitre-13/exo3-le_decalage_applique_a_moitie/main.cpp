#include <iostream>
#include <string>
#include <vector>

int main()
{
    int n = 0;
    std::cin >> n;

    long long ox = 0;
    long long oz = 0;
    for (int i = 0; i < n; ++i)
    {
        long long dx = 0;
        long long dz = 0;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long tx = 0, ty = 0, tz = 0;
    std::cin >> tx >> ty >> tz;

    int m = 0;
    std::cin >> m;

    std::cout << "DECALAGE " << ox << ' ' << oz << '\n';

    if (m == 0)
    {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    const long long cx = tx + ox;
    const long long cy = ty;
    const long long cz = tz + oz;

    std::vector<std::string> decroches;

    for (int i = 0; i < m; ++i)
    {
        std::string nom;
        std::string type;
        long long x = 0, y = 0, z = 0;
        std::cin >> nom >> type >> x >> y >> z;

        long long jx = x;
        long long jy = y;
        long long jz = z;
        if (type == "S")
        {
            jx = x + ox;
            jz = z + oz;
        }

        const long long mx = x;
        const long long my = y;
        const long long mz = z;

        std::cout << nom << " JUSTE " << (jx - cx) << ' ' << (jy - cy) << ' ' << (jz - cz)
                  << " MOITIE " << (mx - cx) << ' ' << (my - cy) << ' ' << (mz - cz) << '\n';

        if (jx != mx || jy != my || jz != mz)
        {
            decroches.push_back(nom);
        }
    }

    std::cout << "DECROCHES";
    if (decroches.empty())
    {
        std::cout << " AUCUN";
    }
    for (const std::string& d : decroches)
    {
        std::cout << ' ' << d;
    }
    std::cout << '\n';
    return 0;
}