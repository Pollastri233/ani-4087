#include <iostream>
#include <string>
using namespace std;

// Rapport a/b avec deux decimales, arrondi au plus proche, en entiers
void afficherRapport(const string& nom, long long a, long long b) {
    if (b == 0) return;
    long long centiemes = (200 * a + b) / (2 * b);
    cout << nom << ' ' << centiemes / 100 << '.'
         << (centiemes % 100) / 10 << centiemes % 10 << '\n';
}

int main() {
    long long frequence = 0;
    long long tailleMiseAuPoint = 0, tailleLivrable = 0;
    long long demarrageMiseAuPoint = 0, demarrageLivrable = 0;
    int nombre = 0;
    cin >> frequence;
    cin >> tailleMiseAuPoint >> tailleLivrable;
    cin >> demarrageMiseAuPoint >> demarrageLivrable;
    cin >> nombre;

    long long sommeMiseAuPoint = 0, sommeLivrable = 0;
    int faussesAlertes = 0, vraisProblemes = 0;

    for (int i = 1; i <= nombre; ++i) {
        long long d = 0, r = 0;
        cin >> d >> r;
        bool okMiseAuPoint = d * frequence <= 10000;
        bool okLivrable = r * frequence <= 10000;

        string verdict = "A_VERIFIER";
        if (okMiseAuPoint && okLivrable) verdict = "RIEN";
        else if (!okMiseAuPoint && okLivrable) verdict = "FAUSSE_ALERTE";
        else if (!okMiseAuPoint && !okLivrable) verdict = "VRAI_PROBLEME";

        if (verdict == "FAUSSE_ALERTE") ++faussesAlertes;
        if (!okLivrable) ++vraisProblemes;

        sommeMiseAuPoint += d;
        sommeLivrable += r;

        cout << i << ' ' << (okMiseAuPoint ? "OK" : "TROP") << ' '
             << (okLivrable ? "OK" : "TROP") << ' ' << verdict << '\n';
    }

    afficherRapport("TAILLE", tailleMiseAuPoint, tailleLivrable);
    afficherRapport("DEMARRAGE", demarrageMiseAuPoint, demarrageLivrable);
    if (nombre > 0) afficherRapport("IMAGE", sommeMiseAuPoint, sommeLivrable);
    cout << "FAUSSES_ALERTES " << faussesAlertes
         << " VRAIS_PROBLEMES " << vraisProblemes << '\n';
    return 0;
}
