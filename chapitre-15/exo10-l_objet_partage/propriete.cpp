#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long arrivee;
    int id;
    std::string action;
};

int main()
{
    int n = 0;
    std::cin >> n;

    std::vector<Message> messages;
    for (int i = 0; i < n; ++i) {
        long long t = 0;
        long long lat = 0;
        Message m;
        std::cin >> t >> m.id >> m.action >> lat;
        m.arrivee = t + lat;
        messages.push_back(m);
    }

    // Tri stable : a arrivee egale, on garde l'ordre de l'entree.
    std::stable_sort(messages.begin(), messages.end(),
                     [](const Message& a, const Message& b) { return a.arrivee < b.arrivee; });

    int proprietaire = 0;
    int accordes = 0;
    int refuses = 0;
    int ignores = 0;

    for (const Message& m : messages) {
        std::string resultat;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                resultat = "ACCORDE";
                ++accordes;
            } else {
                resultat = "REFUSE";
                ++refuses;
            }
        } else {
            if (proprietaire == m.id) {
                proprietaire = 0;
                resultat = "RENDU";
            } else {
                resultat = "IGNORE";
                ++ignores;
            }
        }
        std::cout << m.arrivee << " " << m.id << " " << m.action << " " << resultat << "\n";
    }

    std::cout << "ACCORDES " << accordes << " REFUSES " << refuses << " IGNORES " << ignores << "\n";
    std::cout << "PROPRIETAIRE " << proprietaire << "\n";
    return 0;
}
