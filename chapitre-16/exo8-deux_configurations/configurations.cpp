#include <iostream>
#include <string>

using namespace std;

// Rapport a / b avec deux chiffres apres le point, arrondi au plus proche,
// calcule en entiers.
string rapport(long long a, long long b) {
    if (b == 0) return "0.00";
    long long centiemes = (200 * a + b) / (2 * b);
    long long cent = centiemes % 100;
    return to_string(centiemes / 100) + "." + (cent < 10 ? "0" : "") + to_string(cent);
}

int main() {
    long long f, sd, sr, td, tr;
    int n;
    cin >> f >> sd >> sr >> td >> tr >> n;

    long long sommeD = 0, sommeR = 0;
    int faussesAlertes = 0, vraisProblemes = 0;

    for (int i = 1; i <= n; i++) {
        long long d, r;
        cin >> d >> r;
        sommeD += d;
        sommeR += r;

        // Budget en entiers : t x F <= 10000
        bool okD = (d * f <= 10000);
        bool okR = (r * f <= 10000);

        string verdict;
        if (okD && okR) {
            verdict = "RIEN";
        } else if (!okD && okR) {
            verdict = "FAUSSE_ALERTE";
            faussesAlertes++;
        } else if (!okD && !okR) {
            verdict = "VRAI_PROBLEME";
        } else {
            verdict = "A_VERIFIER";
        }
        if (!okR) vraisProblemes++;

        cout << i << " " << (okD ? "OK" : "TROP") << " " << (okR ? "OK" : "TROP") << " " << verdict << "\n";
    }

    cout << "TAILLE " << rapport(sd, sr) << "\n";
    cout << "DEMARRAGE " << rapport(td, tr) << "\n";
    if (n > 0) cout << "IMAGE " << rapport(sommeD, sommeR) << "\n";   // sur les sommes
    cout << "FAUSSES_ALERTES " << faussesAlertes << " VRAIS_PROBLEMES " << vraisProblemes << "\n";
    return 0;
}
