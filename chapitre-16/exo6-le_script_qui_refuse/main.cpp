#include <cctype>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Appareil {
    std::string serie;
    std::string etat;
    std::string abi;
};

struct Scenario {
    std::string configuration;
    std::string depot;
    std::string cle;
    std::string journal;
    std::vector<Appareil> appareils;
    std::string mode;
    int codes[4];
};

static std::string normaliser(const std::string& chemin) {
    std::string resultat;
    for (char c : chemin) {
        if (c == '\\') {
            resultat += '/';
        } else {
            resultat += static_cast<char>(
                std::tolower(static_cast<unsigned char>(c)));
        }
    }
    while (!resultat.empty() && resultat.back() == '/') {
        resultat.pop_back();
    }
    return resultat;
}

static Scenario lireScenario() {
    Scenario sc = {};
    int d = 0;
    std::cin >> sc.configuration >> sc.depot >> sc.cle >> sc.journal >> d;
    for (int i = 0; i < d; ++i) {
        Appareil a;
        std::cin >> a.serie >> a.etat >> a.abi;
        sc.appareils.push_back(a);
    }
    std::cin >> sc.mode;
    if (sc.mode == "POUR_DE_VRAI") {
        for (int& code : sc.codes) {
            std::cin >> code;
        }
    }
    return sc;
}

static void derouler(int s, const Scenario& sc) {
    if (sc.configuration != "Release") {
        std::printf("%d ARRET CONFIGURATION\n", s);
        return;
    }
    std::printf("%d OK CONFIGURATION\n", s);

    if (sc.cle == "AUCUNE") {
        std::printf("%d ARRET CLE_ABSENTE\n", s);
        return;
    }
    const std::string prefixe = normaliser(sc.depot) + "/";
    if (normaliser(sc.cle).compare(0, prefixe.size(), prefixe) == 0) {
        std::printf("%d ARRET CLE_DANS_LE_DEPOT\n", s);
        return;
    }
    std::printf("%d OK CLE\n", s);

    if (sc.journal == "OUI") {
        std::printf("%d OK JOURNAL\n", s);
    } else {
        std::printf("%d REMARQUE JOURNAL\n", s);
    }

    int prets = 0;
    bool nonAutorise = false;
    bool horsLigne = false;
    bool melangees = false;
    std::string abi;
    for (const Appareil& a : sc.appareils) {
        if (a.etat == "device") {
            if (prets == 0) {
                abi = a.abi;
            } else if (a.abi != abi) {
                melangees = true;
            }
            ++prets;
        } else if (a.etat == "unauthorized") {
            nonAutorise = true;
        } else if (a.etat == "offline") {
            horsLigne = true;
        }
    }

    if (prets == 0) {
        const char* raison = nonAutorise ? "NON_AUTORISE"
                             : horsLigne ? "HORS_LIGNE"
                                         : "AUCUN_APPAREIL";
        std::printf("%d ARRET %s\n", s, raison);
        return;
    }
    std::printf("%d OK APPAREILS %d\n", s, prets);

    if (melangees) {
        std::printf("%d ARRET ABI_MELANGEES\n", s);
        return;
    }
    std::printf("%d OK ABI %s\n", s, abi.c_str());
    std::printf("%d TOUT_PASSE\n", s);

    if (sc.mode != "POUR_DE_VRAI") {
        std::printf("%d RIEN_FAIT\n", s);
        return;
    }

    const char* etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};
    for (int i = 0; i < 4; ++i) {
        if (sc.codes[i] != 0) {
            std::printf("%d ECHEC %s\n", s, etapes[i]);
            return;
        }
        std::printf("%d FAIT %s\n", s, etapes[i]);
    }
    std::printf("%d LIVRE\n", s);
}

int main() {
    int total = 0;
    if (!(std::cin >> total) || total <= 0) {
        std::printf("AUCUN\n");
        return 0;
    }
    for (int s = 1; s <= total; ++s) {
        derouler(s, lireScenario());
    }
    return 0;
}
