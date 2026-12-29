#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    if (!(cin >> n)) n = 0;

    const long long seuil = 102400;   // cent kilooctets
    long long total = 0;              // 64 bits : un paquet depasse deux milliards
    long long gain = 0;
    bool aucun = true;

    for (int i = 0; i < n; i++) {
        string chemin, type;
        long long octets;
        cin >> chemin >> octets >> type;

        string verdict;
        long long r = 0;
        if (type == "TEXTURE") {
            long long livree, employee;
            cin >> livree >> employee;
            if (livree > employee) {
                long long rapport = livree / employee;
                r = rapport * rapport;   // des pixels, pas des cotes
                verdict = "REDUIRE " + to_string(r);
            } else {
                verdict = "NECESSAIRE";
            }
        } else if (type == "EXECUTABLE") {
            string config;
            cin >> config;
            verdict = (config == "Release") ? "NECESSAIRE" : "REFAIRE_EN_RELEASE";
        } else {
            verdict = "A_JUSTIFIER";
        }

        total += octets;
        if (octets > seuil) {
            cout << chemin << " " << octets << " " << verdict << "\n";
            aucun = false;
            if (r > 0) gain += octets - octets / r;
        }
    }

    if (aucun) cout << "AUCUN\n";
    cout << "TOTAL " << total << "\n";
    cout << "GAIN " << gain << "\n";
    cout << "APRES " << total - gain << "\n";
    return 0;
}
