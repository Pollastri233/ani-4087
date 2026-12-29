#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// Retire les sequences ESC [ chiffres ; m (ESC peut aussi etre ecrit ^[)
string retirerCouleurs(const string& ligne) {
    string propre;
    size_t i = 0;
    while (i < ligne.size()) {
        size_t debut = 0;
        if (ligne[i] == 27 && i + 1 < ligne.size() && ligne[i + 1] == '[') debut = 2;
        else if (ligne.compare(i, 3, "^[[") == 0) debut = 3;

        if (debut > 0) {
            size_t j = i + debut;
            while (j < ligne.size() &&
                   (isdigit(static_cast<unsigned char>(ligne[j])) || ligne[j] == ';')) ++j;
            if (j < ligne.size() && ligne[j] == 'm') {
                i = j + 1;
                continue;
            }
        }
        propre += ligne[i];
        ++i;
    }
    return propre;
}

bool estSerie(const string& champ) {
    size_t deuxPoints = champ.find(':');
    string nom = champ.substr(0, deuxPoints);
    bool aLettreOuChiffre = false;
    for (unsigned char c : nom) {
        if (isalnum(c)) aLettreOuChiffre = true;
        else if (c != '.' && c != '_' && c != '-') return false;
    }
    if (!aLettreOuChiffre) return false;

    if (deuxPoints != string::npos) {
        string port = champ.substr(deuxPoints + 1);
        if (port.empty()) return false;
        for (unsigned char c : port) {
            if (!isdigit(c)) return false;
        }
    }
    return true;
}

int main() {
    string ligne;
    bool enteteTrouvee = false;
    int appareils = 0, prets = 0;
    bool nonAutorise = false, horsLigne = false, abiMelangees = false;
    string serieCible, abiCible;

    while (getline(cin, ligne)) {
        istringstream flux(retirerCouleurs(ligne));
        vector<string> champs;
        string champ;
        while (flux >> champ) champs.push_back(champ);

        if (!enteteTrouvee) {
            if (!champs.empty() && champs[0] == "SERIAL") enteteTrouvee = true;
            continue;
        }
        if (champs.size() < 4 || !estSerie(champs[0])) continue;

        const string& serie = champs[0];
        const string& etat = champs[1];
        const string& abi = champs.back();
        ++appareils;
        cout << appareils << ' ' << serie << ' ' << etat << '\n';

        if (etat == "device") {
            ++prets;
            if (prets == 1) {
                serieCible = serie;
                abiCible = abi;
            } else if (abi != abiCible) {
                abiMelangees = true;
            }
        } else if (etat == "unauthorized") {
            nonAutorise = true;
        } else if (etat == "offline") {
            horsLigne = true;
        }
    }

    cout << "APPAREILS " << appareils << " PRETS " << prets << '\n';
    if (prets == 0) {
        if (nonAutorise) cout << "NON_AUTORISE\n";
        else if (horsLigne) cout << "HORS_LIGNE\n";
        else cout << "AUCUN\n";
    } else if (abiMelangees) {
        cout << "ABI_MELANGEES\n";
    } else {
        cout << "CIBLE " << serieCible << ' ' << abiCible << '\n';
    }
    return 0;
}
