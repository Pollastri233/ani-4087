#include <iostream>
#include <string>

int main()
{
    int n = 0;
    int nbTrames = 0;
    std::cin >> n >> nbTrames;

    bool empruntee = false;
    int reussies = 0;
    int refusees = 0;
    int liberations = 0;
    int premiereFuite = 0;

    for (int t = 1; t <= nbTrames; ++t) {
        std::string mot;
        std::cin >> mot;

        // Chaque trame commence par un emprunt.
        if (empruntee) {
            ++refusees;
            std::cout << t << " BLOQUEE\n";
            continue;
        }
        empruntee = true;
        ++reussies;

        if (mot == "sortie") {
            // Sortie anticipee : l'image n'est jamais rendue.
            if (premiereFuite == 0) {
                premiereFuite = t;
            }
            std::cout << t << " FUITE\n";
        } else if (mot == "double") {
            // Second emprunt refuse, puis liberation.
            ++refusees;
            empruntee = false;
            ++liberations;
            std::cout << t << " DOUBLE\n";
        } else {
            empruntee = false;
            ++liberations;
            std::cout << t << " OK\n";
        }
    }

    std::cout << "REUSSIES " << reussies << "\n";
    std::cout << "REFUSEES " << refusees << "\n";
    std::cout << "LIBERATIONS " << liberations << "\n";
    std::cout << "ECART " << (reussies - liberations) << "\n";
    if (premiereFuite == 0) {
        std::cout << "PREMIERE FUITE AUCUNE\n";
    } else {
        std::cout << "PREMIERE FUITE " << premiereFuite << "\n";
    }
    return 0;
}
