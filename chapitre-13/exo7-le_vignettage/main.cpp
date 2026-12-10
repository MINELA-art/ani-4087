#include <iostream>

int main() {
    int vmax, f, pf, po, hz, n;
    if (!(std::cin >> vmax >> f >> pf >> po >> hz >> n)) return 0;

    int closing = 0, maximum = 0, shaded = 0;
    for (int i = 1; i <= n; ++i) {
        int speed;
        std::cin >> speed;
        if (speed > vmax) speed = vmax;
        const int target = f * speed / vmax;

        if (target > closing) {
            closing += pf;
            if (closing > target) closing = target;
        } else if (target < closing) {
            closing -= po;
            if (closing < target) closing = target;
        }

        if (closing > maximum) maximum = closing;
        if (closing > 0) ++shaded;
        std::cout << i << " " << target << " " << closing << "\n";
    }

    if (n == 0) {
        // No per-image lines.
    }

    int closingImages = (f + pf - 1) / pf;
    int closingMs = closingImages * 1000 / hz;
    int openingImages = (f + po - 1) / po;
    int openingMs = openingImages * 1000 / hz;

    std::cout << "FERMETURE " << closingImages << " IMAGES " << closingMs << " MS\n";
    std::cout << "OUVERTURE " << openingImages << " IMAGES " << openingMs << " MS\n";
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << shaded << "\n";
}
