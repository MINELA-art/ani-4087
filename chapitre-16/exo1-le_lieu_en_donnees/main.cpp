#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

// Un lieu : chaque identifiant porte un nom, et chaque nom un identifiant.
struct Lieu {
    map<int, string> parId;
    map<string, int> parNom;
};

// Nom de l'element qui porte cet identifiant, ou ABSENT.
string chercher(const Lieu& lieu, int id) {
    auto it = lieu.parId.find(id);
    if (it == lieu.parId.end()) return "ABSENT";
    return it->second;
}

// Une commande gardee retient les numeros, pas le nom.
struct Garde {
    int idStable;
    int idReutilise;
    string nom;
};

int main() {
    int n;
    if (!(cin >> n)) n = 0;

    Lieu stable, reutilise;
    int compteur = 1;
    vector<Garde> gardes;
    int erreurs = 0;

    for (int i = 0; i < n; i++) {
        string op;
        cin >> op;

        if (op == "AJOUT") {
            string nom;
            cin >> nom;

            // STABLE : le compteur monte et ne descend jamais
            stable.parId[compteur] = nom;
            stable.parNom[nom] = compteur;
            compteur++;

            // REUTILISE : le plus petit numero libre
            int libre = 1;
            while (reutilise.parId.count(libre)) libre++;
            reutilise.parId[libre] = nom;
            reutilise.parNom[nom] = libre;
        } else if (op == "SUPPR") {
            string nom;
            cin >> nom;
            stable.parId.erase(stable.parNom[nom]);
            stable.parNom.erase(nom);
            reutilise.parId.erase(reutilise.parNom[nom]);
            reutilise.parNom.erase(nom);
        } else if (op == "GARDE") {
            string nom;
            cin >> nom;
            gardes.push_back({stable.parNom[nom], reutilise.parNom[nom], nom});
        } else if (op == "RETROUVE") {
            int g;
            cin >> g;
            const Garde& garde = gardes[g - 1];
            string x = chercher(stable, garde.idStable);
            string y = chercher(reutilise, garde.idReutilise);
            cout << g << " STABLE " << x << " REUTILISE " << y << "\n";
            if (y != "ABSENT" && y != garde.nom) erreurs++;
        }
    }

    if (stable.parId.empty()) {
        cout << "AUCUN\n";
    } else {
        for (const auto& e : stable.parId) {
            cout << e.first << " " << e.second << "\n";
        }
    }
    cout << "PROCHAIN " << compteur << "\n";
    cout << "ERREURS " << erreurs << "\n";
    return 0;
}
