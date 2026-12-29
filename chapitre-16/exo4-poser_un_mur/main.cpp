#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Mur {
    int id;
    long long x1, z1, x2, z2;
};

int main() {
    int n;
    if (!(cin >> n)) n = 0;

    vector<Mur> faites;     // ce qui est fait (et donc dans le lieu)
    vector<Mur> defaites;   // ce qui est defait
    int prochainId = 1;     // jamais redonne

    int boutonAvant = 0;
    long long coinX = 0, coinZ = 0;        // premier coin
    long long courantX = 0, courantZ = 0;  // dernier point tenu

    for (int t = 1; t <= n; t++) {
        string mot;
        cin >> mot;
        string phase;

        if (mot == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                defaites.push_back(faites.back());
                faites.pop_back();
                phase = "ANNULE";
            }
        } else if (mot == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                faites.push_back(defaites.back());   // garde son identifiant
                defaites.pop_back();
                phase = "REFAIT";
            }
        } else {
            int b = stoi(mot);
            long long x, z;
            cin >> x >> z;

            if (b == 1 && boutonAvant == 0) {
                coinX = x;
                coinZ = z;
                courantX = x;
                courantZ = z;
                phase = "DEBUT";
            } else if (b == 1 && boutonAvant == 1) {
                // apercu : rien n'est cree
                courantX = x;
                courantZ = z;
                phase = "APERCU";
            } else if (b == 0 && boutonAvant == 1) {
                // relache : le point de cette image ne compte pas
                long long dx = courantX - coinX;
                long long dz = courantZ - coinZ;
                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    faites.push_back({prochainId, coinX, coinZ, courantX, courantZ});
                    prochainId++;
                    defaites.clear();
                    phase = "POSE";
                }
            } else {
                phase = "VISEE";
            }
            boutonAvant = b;
        }

        cout << t << " " << phase << " " << faites.size() << " " << faites.size() << " "
             << defaites.size() << "\n";
    }

    vector<Mur> lieu = faites;
    sort(lieu.begin(), lieu.end(), [](const Mur& a, const Mur& b) { return a.id < b.id; });
    if (lieu.empty()) {
        cout << "AUCUN\n";
    } else {
        for (const Mur& m : lieu) {
            cout << "MUR " << m.id << " " << m.x1 << " " << m.z1 << " " << m.x2 << " " << m.z2 << "\n";
        }
    }
    return 0;
}
