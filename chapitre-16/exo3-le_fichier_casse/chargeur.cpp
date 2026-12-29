#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Coupe une ligne en mots.
vector<string> mots(const string& ligne) {
    vector<string> resultat;
    istringstream flux(ligne);
    string mot;
    while (flux >> mot) resultat.push_back(mot);
    return resultat;
}

// Entier positif ecrit seulement avec des chiffres.
bool entierPositif(const string& s, long long& valeur) {
    if (s.empty() || s.size() > 18) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    valeur = atoll(s.c_str());
    return valeur > 0;
}

// Nombre a virgule lu en entier, sans reste.
bool nombre(const string& s, double& valeur) {
    if (s.empty()) return false;
    char* fin = nullptr;
    valeur = strtod(s.c_str(), &fin);
    return *fin == '\0' && isfinite(valeur);
}

int main() {
    string ligne;

    // Ligne 1 : l'en-tete
    vector<string> entete;
    if (getline(cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        entete = mots(ligne);
    }
    long long prochain = 0;
    if (entete.size() != 4 || entete[0] != "lieu" || !entierPositif(entete[3], prochain)) {
        cout << "REFUS ENTETE\n";
        cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }
    if (entete[2] != "1") {
        cout << "REFUS VERSION\n";
        cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    set<long long> charges;
    long long plusGrandId = 0;
    int ignores = 0, corriges = 0;
    int k = 1;

    while (getline(cin, ligne)) {
        k++;
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        vector<string> m = mots(ligne);

        // TRONQUEE : 13 mots, le mot element, un id et dix nombres lisibles
        bool lisible = (m.size() == 13 && m[0] == "element");
        long long id = 0;
        double v[10];
        if (lisible && !entierPositif(m[1], id)) lisible = false;
        for (int i = 0; lisible && i < 10; i++) {
            if (!nombre(m[3 + i], v[i])) lisible = false;
        }
        if (!lisible) {
            cout << k << " IGNOREE TRONQUEE\n";
            ignores++;
            continue;
        }

        // FORME
        if (m[2] != "cube" && m[2] != "plan" && m[2] != "sphere") {
            cout << k << " IGNOREE FORME\n";
            ignores++;
            continue;
        }

        // DOUBLON : compare aux elements deja charges
        if (charges.count(id)) {
            cout << k << " IGNOREE DOUBLON\n";
            ignores++;
            continue;
        }

        // TAILLE : v[7], v[8], v[9]
        if (v[7] <= 0 || v[8] <= 0 || v[9] <= 0) {
            cout << k << " IGNOREE TAILLE\n";
            ignores++;
            continue;
        }

        // ORIENTATION : v[3..6] = qx qy qz qw
        double longueur = sqrt(v[3] * v[3] + v[4] * v[4] + v[5] * v[5] + v[6] * v[6]);
        if (longueur < 0.000001) {
            cout << k << " IGNOREE ORIENTATION\n";
            ignores++;
            continue;
        }

        // L'element est charge
        charges.insert(id);
        if (id > plusGrandId) plusGrandId = id;

        if (fabs(longueur - 1.0) > 0.001) {
            for (int i = 3; i <= 6; i++) v[i] = v[i] / longueur;
            printf("%d CORRIGEE %.4f %.4f %.4f %.4f\n", k, v[3], v[4], v[5], v[6]);
            fflush(stdout);
            corriges++;
        } else {
            cout << k << " OK\n";
        }
    }

    long long p = prochain;
    if (plusGrandId + 1 > p) p = plusGrandId + 1;

    cout << "CHARGES " << charges.size() << " IGNORES " << ignores << " CORRIGES " << corriges << "\n";
    cout << "PROCHAIN " << p << "\n";
    return 0;
}
