#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    int P, C;
    std::cin >> P >> C;

    if (P == 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    std::vector<std::string> configs(C);
    std::map<std::string, int> indice;
    for (int c = 0; c < C; ++c) {
        std::cin >> configs[c];
        indice[configs[c]] = c;
    }

    std::vector<std::string> noms(P);
    std::vector<std::vector<int>> note(P, std::vector<int>(C, 0));      // note par configuration
    std::vector<std::vector<int>> passage(P, std::vector<int>(C, 0));   // note par rang de passage
    std::vector<std::vector<int>> classement(P);                        // indices, meilleur d'abord

    for (int p = 0; p < P; ++p) {
        std::cin >> noms[p];
        for (int k = 0; k < C; ++k) {
            std::string cfg;
            int valeur;
            std::cin >> cfg >> valeur;
            note[p][indice[cfg]] = valeur;
            passage[p][k] = valeur;
        }

        // Tri stable : à note égale, l'ordre de la ligne des noms est conservé
        std::vector<int> ordre(C);
        for (int c = 0; c < C; ++c) ordre[c] = c;
        std::stable_sort(ordre.begin(), ordre.end(),
                         [&](int a, int b) { return note[p][a] > note[p][b]; });
        classement[p] = ordre;

        std::cout << noms[p];
        for (int c = 0; c < C; ++c) std::cout << " " << configs[ordre[c]];
        std::cout << "\n";
    }

    // Classements identiques ?
    bool identiques = true;
    for (int p = 1; p < P; ++p) {
        if (classement[p] != classement[0]) identiques = false;
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << "\n";

    // Moyennes par configuration, en dixièmes, tronquées
    for (int c = 0; c < C; ++c) {
        long long somme = 0;
        for (int p = 0; p < P; ++p) somme += note[p][c];
        std::cout << "MOYENNE " << configs[c] << " " << somme * 10 / P << "\n";
    }

    // Moyennes par rang de passage, en dixièmes, tronquées
    for (int k = 0; k < C; ++k) {
        long long somme = 0;
        for (int p = 0; p < P; ++p) somme += passage[p][k];
        std::cout << "PASSAGE " << (k + 1) << " " << somme * 10 / P << "\n";
    }

    // Une même configuration au rang donné chez tout le monde ?
    auto partout = [&](int rang) {
        if (rang >= C) return -1;
        const int ref = classement[0][rang];
        for (int p = 1; p < P; ++p) {
            if (classement[p][rang] != ref) return -1;
        }
        return ref;
    };

    const int premier = partout(0);
    const int second = partout(1);
    std::cout << "PREMIER_PARTOUT "
              << (premier >= 0 ? configs[premier] : std::string("AUCUNE")) << "\n";
    std::cout << "SECOND_PARTOUT "
              << (second >= 0 ? configs[second] : std::string("AUCUNE")) << "\n";
    return 0;
}