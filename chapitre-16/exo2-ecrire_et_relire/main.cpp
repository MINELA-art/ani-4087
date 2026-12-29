#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

// Ecrit v avec k chiffres significatifs, comme dans le fichier.
string ecrire(float v, int k) {
    char texte[64];
    snprintf(texte, sizeof(texte), "%.*g", k, v);
    return texte;
}

int main() {
    int n;
    if (!(cin >> n)) n = 0;

    int perdus[2] = {0, 0};
    int differents[2] = {0, 0};
    int chiffres[2] = {6, 9};

    for (int i = 1; i <= n; i++) {
        string lu;
        cin >> lu;
        float v = strtof(lu.c_str(), nullptr);

        cout << i;
        for (int j = 0; j < 2; j++) {
            string t1 = ecrire(v, chiffres[j]);       // premier fichier
            float r = strtof(t1.c_str(), nullptr);    // relu, en float
            string t2 = ecrire(r, chiffres[j]);       // second fichier

            bool garde = (r == v);
            bool meme = (t1 == t2);
            if (!garde) perdus[j]++;
            if (!meme) differents[j]++;

            cout << " " << t1 << " " << (garde ? "GARDE" : "PERDU") << " "
                 << (meme ? "MEME" : "DIFFERENT");
        }
        cout << "\n";
    }

    cout << "SIX PERDUS " << perdus[0] << " DIFFERENTS " << differents[0] << "\n";
    cout << "NEUF PERDUS " << perdus[1] << " DIFFERENTS " << differents[1] << "\n";
    return 0;
}
