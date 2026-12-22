#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

struct Hote
{
    std::string ip;
    std::string code;
    long long derniere;
};

int main()
{
    long long delai = 0;
    int n = 0;
    std::cin >> delai >> n;

    std::vector<Hote> hotes;
    int arrivees = 0;
    int partis = 0;

    for (int e = 0; e < n; ++e)
    {
        long long t = 0;
        std::string type;
        std::cin >> t >> type;

        // Retrait des hotes silencieux, dans l'ordre de la liste
        for (std::size_t i = 0; i < hotes.size();)
        {
            if (t - hotes[i].derniere > delai)
            {
                std::cout << t << " PARTI " << hotes[i].ip << ' ' << hotes[i].code << '\n';
                hotes.erase(hotes.begin() + static_cast<std::ptrdiff_t>(i));
                ++partis;
            }
            else
            {
                ++i;
            }
        }

        if (type == "BALISE")
        {
            std::string ip;
            std::string code;
            std::cin >> ip >> code;

            bool connu = false;
            for (Hote& h : hotes)
            {
                if (h.ip == ip && h.code == code)
                {
                    h.derniere = t;
                    connu = true;
                }
            }
            if (!connu)
            {
                hotes.push_back({ip, code, t});
                ++arrivees;
            }
        }
        else if (hotes.empty())
        {
            std::cout << t << " VIDE\n";
        }
        else
        {
            for (const Hote& h : hotes)
            {
                std::cout << t << " HOTE " << h.ip << ' ' << h.code << ' ' << t - h.derniere << '\n';
            }
        }
    }

    std::cout << "ARRIVEES " << arrivees << " PARTIS " << partis << '\n';
    return 0;
}
