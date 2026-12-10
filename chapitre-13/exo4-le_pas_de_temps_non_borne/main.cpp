#include <iostream>
#include <cstdint>
#include <cstdlib>

int main() {
    long long v, b, d;
    long long t0;
    int n;
    if (!(std::cin >> v >> b >> d)) return 0;
    std::cin >> t0 >> n;
    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    long long distanceWithout = 0, distanceWith = 0;
    long long maxWithout = 0, maxWith = 0;
    int imageWithout = 0, imageWith = 0, replaces = 0;
    long long previous = t0;

    for (int i = 1; i <= n; ++i) {
        long long t;
        int p;
        std::cin >> t >> p;
        const long long step = t - previous;
        previous = t;

        const long long moveWithout = v * step * p;
        distanceWithout += moveWithout;
        const long long absWithout = std::llabs(moveWithout);
        if (absWithout > maxWithout) {
            maxWithout = absWithout;
            imageWithout = i;
        }

        long long bounded = step;
        if (bounded < 0 || bounded > b) {
            bounded = d;
            ++replaces;
        }
        const long long moveWith = v * bounded * p;
        distanceWith += moveWith;
        const long long absWith = std::llabs(moveWith);
        if (absWith > maxWith) {
            maxWith = absWith;
            imageWith = i;
        }
    }

    std::cout << "SANS_BORNE DISTANCE " << distanceWithout << " SAUT " << maxWithout;
    if (maxWithout == 0) std::cout << " IMAGE AUCUNE";
    else std::cout << " IMAGE " << imageWithout;
    std::cout << "\n";

    std::cout << "AVEC_BORNE DISTANCE " << distanceWith << " SAUT " << maxWith;
    if (maxWith == 0) std::cout << " IMAGE AUCUNE";
    else std::cout << " IMAGE " << imageWith;
    std::cout << "\nREMPLACES " << replaces << "\n";
}
