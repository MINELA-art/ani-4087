#include <iostream>
#include <cstdlib>

int main() {
    int threshold, angle, n;
    if (!(std::cin >> threshold >> angle)) return 0;
    std::cin >> n;
    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool armed = false;
    int cumulative = 0, cranks = 0, noArm = 0;

    for (int i = 1; i <= n; ++i) {
        int axis;
        std::cin >> axis;
        int pivot = 0;

        if (std::abs(axis) > threshold) {
            ++noArm;
        }
        if (!armed && std::abs(axis) > threshold) {
            pivot = axis > 0 ? angle : -angle;
            cumulative += pivot;
            ++cranks;
            armed = true;
        } else if (armed && 2 * std::abs(axis) < threshold) {
            armed = false;
        }

        int yaw = (cumulative % 360 + 360) % 360;
        std::cout << i << " " << pivot << " " << yaw << "\n";
    }

    std::cout << "CRANS " << cranks << " SANS_ARMEMENT " << noArm << "\n";
}
