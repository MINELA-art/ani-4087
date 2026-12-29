#include <iostream>
#include <set>
#include <string>
#include <utility>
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

// Le dossier : ce qui precede le dernier /.
string dossier(const string& chemin) {
    size_t pos = chemin.rfind('/');
    if (pos == string::npos) return "";
    return chemin.substr(0, pos);
}

int main() {
    string travail, depot;
    int k;
    cin >> travail >> depot >> k;
    depot = normaliser(depot);

    set<pair<string, string>> endroits;
    bool toutesIci = true;
    bool dansLeDepot = false;

    for (int i = 1; i <= k; i++) {
        string machine, chemin;
        cin >> machine >> chemin;
        chemin = normaliser(chemin);

        bool ici = (machine == travail);
        bool dedans = ici && chemin.compare(0, depot.size() + 1, depot + "/") == 0;
        if (!ici) toutesIci = false;
        if (dedans) dansLeDepot = true;
        endroits.insert({machine, dossier(chemin)});

        cout << i << " " << (ici ? "ICI" : "AILLEURS") << " "
             << (dedans ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT") << "\n";
    }

    string machineMdp, cheminMdp;
    cin >> machineMdp >> cheminMdp;
    bool mdpACote = endroits.count({machineMdp, dossier(normaliser(cheminMdp))}) > 0;

    int e = endroits.size();
    cout << "ENDROITS " << e << "\n";

    bool probleme = dansLeDepot;
    if (e < 3) {
        cout << "MANQUE_ENDROITS\n";
        probleme = true;
    }
    if (toutesIci) {
        cout << "AUCUNE_COPIE_AILLEURS\n";
        probleme = true;
    }
    if (mdpACote) {
        cout << "MOT_DE_PASSE_A_COTE\n";
        probleme = true;
    }
    cout << (probleme ? "FICHE_A_REPRENDRE" : "FICHE_VALIDE") << "\n";
    return 0;
}
