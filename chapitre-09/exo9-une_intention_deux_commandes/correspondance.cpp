#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Action {
    std::string nom;
    std::string usage;
};

int main()
{
    int a = 0;
    std::cin >> a;
    std::vector<Action> actions(static_cast<size_t>(a));
    for (Action& act : actions) {
        std::cin >> act.nom >> act.usage;
    }

    std::vector<std::vector<std::string>> resultats;

    for (int i = 1; i <= 2; ++i) {
        int u = 0;
        std::cin >> u;

        // La table : c'est le seul endroit qui relie un usage a une commande.
        std::map<std::string, std::string> table;
        for (int j = 0; j < u; ++j) {
            std::string usage;
            std::string commande;
            std::cin >> usage >> commande;
            table[usage] = commande;
        }

        std::cout << "TABLE " << i << "\n";

        std::vector<std::string> commandes(actions.size());
        for (size_t j = 0; j < actions.size(); ++j) {
            auto it = table.find(actions[j].usage);
            if (it == table.end()) {
                std::cout << "INACTIVE " << actions[j].nom << "\n";
            } else {
                commandes[j] = it->second;
            }
        }

        int t = 0;
        std::cin >> t;

        std::vector<bool> avant(actions.size(), false);
        std::vector<std::string> lignes;

        for (int f = 1; f <= t; ++f) {
            int k = 0;
            std::cin >> k;
            std::set<std::string> tenues;
            for (int j = 0; j < k; ++j) {
                std::string c;
                std::cin >> c;
                tenues.insert(c);
            }

            std::string ligne = std::to_string(f);
            bool aucune = true;
            for (size_t j = 0; j < actions.size(); ++j) {
                bool appuyee = !commandes[j].empty() && tenues.count(commandes[j]) > 0;
                if (appuyee && !avant[j]) {
                    ligne += " " + actions[j].nom;
                    aucune = false;
                }
                avant[j] = appuyee;
            }
            if (aucune) {
                ligne += " -";
            }

            std::cout << ligne << "\n";
            lignes.push_back(ligne);
        }

        resultats.push_back(lignes);
    }

    std::cout << "IDENTIQUES " << (resultats[0] == resultats[1] ? "OUI" : "NON") << "\n";
    return 0;
}
