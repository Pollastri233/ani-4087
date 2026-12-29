#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Garde {
    int idStable;
    int idReutilise;
    std::string nom;
};

int main()
{
    int n = 0;
    std::cin >> n;

    // Lieu STABLE : compteur qui ne descend jamais.
    std::map<int, std::string> stable;
    std::map<std::string, int> numeroStable;
    int compteur = 1;

    // Lieu REUTILISE : plus petit numero positif libre.
    std::map<int, std::string> reutilise;
    std::map<std::string, int> numeroReutilise;

    std::vector<Garde> gardes;
    int erreurs = 0;

    for (int i = 0; i < n; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "AJOUT") {
            std::string nom;
            std::cin >> nom;

            stable[compteur] = nom;
            numeroStable[nom] = compteur;
            ++compteur;

            int libre = 1;
            while (reutilise.count(libre) > 0) {
                ++libre;
            }
            reutilise[libre] = nom;
            numeroReutilise[nom] = libre;
        } else if (op == "SUPPR") {
            std::string nom;
            std::cin >> nom;

            auto s = numeroStable.find(nom);
            if (s != numeroStable.end()) {
                stable.erase(s->second);
                numeroStable.erase(s);
            }
            auto r = numeroReutilise.find(nom);
            if (r != numeroReutilise.end()) {
                reutilise.erase(r->second);
                numeroReutilise.erase(r);
            }
        } else if (op == "GARDE") {
            std::string nom;
            std::cin >> nom;
            Garde g;
            g.idStable = numeroStable[nom];
            g.idReutilise = numeroReutilise[nom];
            g.nom = nom;
            gardes.push_back(g);
        } else if (op == "RETROUVE") {
            int g = 0;
            std::cin >> g;
            const Garde& garde = gardes[static_cast<size_t>(g - 1)];

            std::string x = "ABSENT";
            auto s = stable.find(garde.idStable);
            if (s != stable.end()) {
                x = s->second;
            }
            std::string y = "ABSENT";
            auto r = reutilise.find(garde.idReutilise);
            if (r != reutilise.end()) {
                y = r->second;
                if (y != garde.nom) {
                    ++erreurs;
                }
            }
            std::cout << g << " STABLE " << x << " REUTILISE " << y << "\n";
        }
    }

    if (stable.empty()) {
        std::cout << "AUCUN\n";
    } else {
        for (const auto& e : stable) {
            std::cout << e.first << " " << e.second << "\n";
        }
    }
    std::cout << "PROCHAIN " << compteur << "\n";
    std::cout << "ERREURS " << erreurs << "\n";
    return 0;
}
