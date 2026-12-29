#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Retire les sequences de couleur : ESC [ chiffres et ; puis m.
// La forme ecrite ^[[ est aussi acceptee.
string sansCouleurs(const string& ligne) {
    string resultat;
    size_t i = 0;
    while (i < ligne.size()) {
        size_t debut = string::npos;
        if (ligne[i] == '\x1b' && i + 1 < ligne.size() && ligne[i + 1] == '[') {
            debut = i + 2;
        } else if (ligne.compare(i, 3, "^[[") == 0) {
            debut = i + 3;
        }
        if (debut != string::npos) {
            size_t j = debut;
            while (j < ligne.size() && ((ligne[j] >= '0' && ligne[j] <= '9') || ligne[j] == ';')) j++;
            if (j < ligne.size() && ligne[j] == 'm') {
                i = j + 1;
                continue;
            }
        }
        resultat += ligne[i];
        i++;
    }
    return resultat;
}

vector<string> champs(const string& ligne) {
    vector<string> resultat;
    istringstream flux(ligne);
    string mot;
    while (flux >> mot) resultat.push_back(mot);
    return resultat;
}

bool alphanum(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

// Lettres, chiffres, . _ - , puis peut-etre : et un port en chiffres.
// Au moins une lettre ou un chiffre.
bool estSerie(const string& s) {
    size_t i = 0;
    bool unAlphanum = false;
    while (i < s.size() && (alphanum(s[i]) || s[i] == '.' || s[i] == '_' || s[i] == '-')) {
        if (alphanum(s[i])) unAlphanum = true;
        i++;
    }
    if (i == 0) return false;
    if (i < s.size()) {
        if (s[i] != ':') return false;
        i++;
        if (i == s.size()) return false;
        while (i < s.size()) {
            if (s[i] < '0' || s[i] > '9') return false;
            unAlphanum = true;
            i++;
        }
    }
    return unAlphanum;
}

struct Appareil {
    string serie, etat, abi;
};

int main() {
    string ligne;
    bool apresEntete = false;
    vector<Appareil> appareils;

    while (getline(cin, ligne)) {
        vector<string> c = champs(sansCouleurs(ligne));
        if (!apresEntete) {
            if (!c.empty() && c[0] == "SERIAL") apresEntete = true;
            continue;
        }
        if (c.size() >= 4 && estSerie(c[0])) {
            appareils.push_back({c[0], c[1], c.back()});
        }
    }

    int prets = 0;
    bool nonAutorise = false, horsLigne = false, melangees = false;
    const Appareil* premier = nullptr;
    for (size_t i = 0; i < appareils.size(); i++) {
        const Appareil& a = appareils[i];
        cout << i + 1 << " " << a.serie << " " << a.etat << "\n";
        if (a.etat == "device") {
            prets++;
            if (premier == nullptr) {
                premier = &a;
            } else if (a.abi != premier->abi) {
                melangees = true;
            }
        }
        if (a.etat == "unauthorized") nonAutorise = true;
        if (a.etat == "offline") horsLigne = true;
    }

    cout << "APPAREILS " << appareils.size() << " PRETS " << prets << "\n";
    if (prets == 0) {
        if (nonAutorise) {
            cout << "NON_AUTORISE\n";
        } else if (horsLigne) {
            cout << "HORS_LIGNE\n";
        } else {
            cout << "AUCUN\n";
        }
    } else if (melangees) {
        cout << "ABI_MELANGEES\n";
    } else {
        cout << "CIBLE " << premier->serie << " " << premier->abi << "\n";
    }
    return 0;
}
