#include <cmath>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Multiple de pas le plus proche ; a egalite, on s'eloigne de zero.
long long aimanter(long long v, long long pas) {
    long long a = (v < 0) ? -v : v;
    long long q = a / pas;
    long long reste = a % pas;
    if (2 * reste >= pas) q++;
    long long resultat = q * pas;
    return (v < 0) ? -resultat : resultat;
}

// Racine carree entiere, arrondie vers le bas.
long long racineEntiere(long long d) {
    long long s = (long long)sqrt((double)d);
    while (s * s > d) s--;
    while ((s + 1) * (s + 1) <= d) s++;
    return s;
}

struct Mur {
    long long x1, z1, x2, z2;
};

int main() {
    long long pas;
    int n;
    if (!(cin >> pas >> n)) {
        pas = 1;
        n = 0;
    }

    vector<Mur> murs;
    for (int i = 0; i < n; i++) {
        string mode;
        Mur m;
        cin >> mode >> m.x1 >> m.z1 >> m.x2 >> m.z2;
        if (mode == "AIMANTE") {
            m.x1 = aimanter(m.x1, pas);
            m.z1 = aimanter(m.z1, pas);
            m.x2 = aimanter(m.x2, pas);
            m.z2 = aimanter(m.z2, pas);
        }
        murs.push_back(m);
        cout << i + 1 << " " << m.x1 << " " << m.z1 << " " << m.x2 << " " << m.z2 << "\n";
    }

    // Le joint i relie la fin du mur i au debut du suivant, en boucle.
    int joints = 0;
    long long fenteMax = 0;
    for (int i = 0; i < n; i++) {
        const Mur& a = murs[i];
        const Mur& b = murs[(i + 1) % n];
        long long ex = b.x1 - a.x2;
        long long ez = b.z1 - a.z2;
        if (ex == 0 && ez == 0) joints++;
        long long fente = racineEntiere(ex * ex + ez * ez);
        if (fente > fenteMax) fenteMax = fente;
    }

    cout << "JOINTS " << joints << " SUR " << n << "\n";
    cout << "FENTE_MAX " << fenteMax << "\n";
    return 0;
}
