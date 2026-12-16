#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Action {
    std::string nom;
    std::string main;
    std::string commande;
};

static int axe(const std::set<std::string>& tenues, const std::string& plus, const std::string& moins)
{
    int v = 0;
    if (tenues.count(plus) > 0) {
        v += 1;
    }
    if (tenues.count(moins) > 0) {
        v -= 1;
    }
    return v;
}

int main()
{
    const std::map<std::string, std::pair<std::string, std::string>> table = {
        {"SELECT", {"DROITE", "SOURIS_G"}},
        {"GRAB", {"DROITE", "SOURIS_D"}},
        {"MENU", {"GAUCHE", "TAB"}},
        {"MOVE", {"GAUCHE", "FLECHES"}},
        {"AIM_POSE", {"DROITE", "AUCUNE"}},
        {"GRIP_POSE", {"DROITE", "AUCUNE"}},
        {"HAPTIC", {"DROITE", "AUCUNE"}},
        {"SELECT_LEFT", {"GAUCHE", "SOURIS_M"}},
        {"GRAB_LEFT", {"GAUCHE", "MAJ_G"}},
        {"AIM_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"GRIP_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"HAPTIC_LEFT", {"GAUCHE", "AUCUNE"}},
        {"MOVE_RIGHT", {"DROITE", "IJKL"}}
    };

    int a = 0;
    int t = 0;
    std::cin >> a >> t;

    std::vector<Action> actions;
    int droite = 0;
    int gauche = 0;
    for (int i = 0; i < a; ++i) {
        Action act;
        std::string usage;
        std::cin >> act.nom >> usage;
        act.main = "DROITE";
        act.commande = "AUCUNE";
        auto it = table.find(usage);
        if (it != table.end()) {
            act.main = it->second.first;
            act.commande = it->second.second;
        }
        if (act.main == "DROITE") {
            ++droite;
        } else {
            ++gauche;
        }
        std::cout << act.nom << " " << act.main << " " << act.commande << "\n";
        actions.push_back(act);
    }

    const std::set<std::string> lettresTete = {"Z", "Q", "S", "D", "W", "A"};
    int tete = 0;

    for (int f = 1; f <= t; ++f) {
        int k = 0;
        std::cin >> k;
        std::set<std::string> tenues;
        for (int j = 0; j < k; ++j) {
            std::string c;
            std::cin >> c;
            tenues.insert(c);
        }

        bool bougeTete = false;
        for (const std::string& l : lettresTete) {
            if (tenues.count(l) > 0) {
                bougeTete = true;
            }
        }
        if (bougeTete) {
            ++tete;
        }

        std::cout << f;
        for (const Action& act : actions) {
            std::cout << " ";
            if (act.commande == "AUCUNE") {
                std::cout << "-";
            } else if (act.commande == "FLECHES") {
                std::cout << axe(tenues, "F_DROITE", "F_GAUCHE") << "," << axe(tenues, "F_HAUT", "F_BAS");
            } else if (act.commande == "IJKL") {
                std::cout << axe(tenues, "L", "J") << "," << axe(tenues, "I", "K");
            } else {
                std::cout << (tenues.count(act.commande) > 0 ? 1 : 0);
            }
        }
        std::cout << "\n";
    }

    std::cout << "DROITE " << droite << "\n";
    std::cout << "GAUCHE " << gauche << "\n";
    std::cout << "TETE " << tete << "\n";
    return 0;
}
