#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

int main()
{
    const std::map<std::string, int> usages = {
        {"SELECT", 0},        {"GRAB", 1},           {"MENU", 2},
        {"MOVE", 3},          {"AIM_POSE", 4},       {"GRIP_POSE", 5},
        {"HAPTIC", 6},        {"SELECT_LEFT", 7},    {"GRAB_LEFT", 8},
        {"AIM_POSE_LEFT", 9}, {"GRIP_POSE_LEFT", 10},
        {"HAPTIC_LEFT", 11},  {"MOVE_RIGHT", 12}
    };

    int n = 0;
    std::cin >> n;

    std::vector<std::string> noms;
    std::set<std::string> dejaVus;
    bool attache = false;
    long long k = 0;
    int doubles = 0;

    for (int i = 0; i < n; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cree") {
            std::string nom;
            std::string type;
            std::string usage;
            std::cin >> nom >> type >> usage;

            noms.push_back(nom);
            if (!dejaVus.insert(nom).second) {
                ++doubles;
            }

            int u = -1;
            auto it = usages.find(usage);
            if (it != usages.end()) {
                u = it->second;
            }
            std::cout << "ACTION " << noms.size() << " " << nom << " " << type << " " << u << "\n";
        } else if (ordre == "attache") {
            if (attache) {
                std::cout << "ATTACHE REFUSE\n";
            } else {
                attache = true;
                k = static_cast<long long>(noms.size());
                std::cout << "ATTACHE " << k << "\n";
            }
        } else if (ordre == "lit") {
            long long h = 0;
            std::cin >> h;
            long long total = static_cast<long long>(noms.size());

            if (h == 0 || h > total) {
                std::cout << "LIT " << h << " INVALIDE\n";
            } else if (!attache || h > k) {
                std::cout << "LIT " << h << " INCONNUE\n";
            } else {
                std::cout << "LIT " << h << " " << noms[static_cast<size_t>(h - 1)] << "\n";
            }
        }
    }

    std::cout << "ACTIONS " << noms.size() << "\n";
    std::cout << "ATTACHEES " << (attache ? k : 0) << "\n";
    std::cout << "NOMS EN DOUBLE " << doubles << "\n";
    return 0;
}
