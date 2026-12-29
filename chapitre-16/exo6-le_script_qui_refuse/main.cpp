#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Remplace \ par /, passe en minuscules, retire les / de la fin.
string normaliser(string chemin) {
    for (char& c : chemin) {
        if (c == '\\') c = '/';
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    }
    while (!chemin.empty() && chemin.back() == '/') chemin.pop_back();
    return chemin;
}

struct Appareil {
    string serie, etat, abi;
};

int main() {
    int s;
    if (!(cin >> s) || s == 0) {
        cout << "AUCUN\n";
        return 0;
    }

    for (int sc = 1; sc <= s; sc++) {
        // Lecture complete du scenario, meme s'il s'arrete tot
        string config, depot, cle, journal, mode;
        int d;
        cin >> config >> depot >> cle >> journal >> d;
        vector<Appareil> appareils(d);
        for (int i = 0; i < d; i++) {
            cin >> appareils[i].serie >> appareils[i].etat >> appareils[i].abi;
        }
        cin >> mode;
        int codes[4] = {0, 0, 0, 0};
        if (mode == "POUR_DE_VRAI") {
            for (int i = 0; i < 4; i++) cin >> codes[i];
        }

        // Configuration
        if (config != "Release") {
            cout << sc << " ARRET CONFIGURATION\n";
            continue;
        }
        cout << sc << " OK CONFIGURATION\n";

        // Cle
        if (cle == "AUCUNE") {
            cout << sc << " ARRET CLE_ABSENTE\n";
            continue;
        }
        string prefixe = normaliser(depot) + "/";
        if (normaliser(cle).compare(0, prefixe.size(), prefixe) == 0) {
            cout << sc << " ARRET CLE_DANS_LE_DEPOT\n";
            continue;
        }
        cout << sc << " OK CLE\n";

        // Journal : une remarque n'arrete rien
        if (journal == "OUI") {
            cout << sc << " OK JOURNAL\n";
        } else {
            cout << sc << " REMARQUE JOURNAL\n";
        }

        // Appareils
        vector<Appareil> prets;
        bool nonAutorise = false, horsLigne = false;
        for (const Appareil& a : appareils) {
            if (a.etat == "device") prets.push_back(a);
            if (a.etat == "unauthorized") nonAutorise = true;
            if (a.etat == "offline") horsLigne = true;
        }
        if (prets.empty()) {
            if (nonAutorise) {
                cout << sc << " ARRET NON_AUTORISE\n";
            } else if (horsLigne) {
                cout << sc << " ARRET HORS_LIGNE\n";
            } else {
                cout << sc << " ARRET AUCUN_APPAREIL\n";
            }
            continue;
        }
        cout << sc << " OK APPAREILS " << prets.size() << "\n";

        // ABI : seuls les appareils prets comptent
        bool melangees = false;
        for (const Appareil& a : prets) {
            if (a.abi != prets[0].abi) melangees = true;
        }
        if (melangees) {
            cout << sc << " ARRET ABI_MELANGEES\n";
            continue;
        }
        cout << sc << " OK ABI " << prets[0].abi << "\n";

        cout << sc << " TOUT_PASSE\n";
        if (mode != "POUR_DE_VRAI") {
            cout << sc << " RIEN_FAIT\n";
            continue;
        }

        // Pour de vrai : on s'arrete a la premiere etape qui echoue
        const string etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};
        bool echec = false;
        for (int i = 0; i < 4; i++) {
            if (codes[i] == 0) {
                cout << sc << " FAIT " << etapes[i] << "\n";
            } else {
                cout << sc << " ECHEC " << etapes[i] << "\n";
                echec = true;
                break;
            }
        }
        if (!echec) cout << sc << " LIVRE\n";
    }
    return 0;
}
