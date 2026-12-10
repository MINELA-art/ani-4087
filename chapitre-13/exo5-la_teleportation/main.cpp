#include <cstdint>
#include <iostream>

int main() {
    std::int64_t l, px, pz;
    if (!(std::cin >> l)) return 0;
    std::cin >> px >> pz;

    int n;
    std::cin >> n;
    bool held = false;
    bool lastValid = false;
    std::int64_t lastX = px, lastZ = pz;
    int jumps = 0;

    for (int i = 1; i <= n; ++i) {
        int g;
        std::int64_t ox, oy, oz, dx, dy, dz;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1) {
            if (dy >= 0) {
                lastValid = false;
                std::cout << i << " VISE HORS\n";
            } else {
                const std::int64_t denom = -dy;
                lastX = ox + dx * oy / denom;
                lastZ = oz + dz * oy / denom;
                lastValid = (-l <= lastX && lastX <= l &&
                             -l <= lastZ && lastZ <= l);
                if (lastValid)
                    std::cout << i << " VISE " << lastX << " " << lastZ << "\n";
                else
                    std::cout << i << " VISE HORS\n";
            }
        } else if (held) {
            if (lastValid) {
                px = lastX;
                pz = lastZ;
                ++jumps;
                std::cout << i << " SAUT " << px << " " << pz << "\n";
            } else {
                std::cout << i << " ANNULE\n";
            }
        }
        held = (g == 1);
    }

    std::cout << "POSITION " << px << " " << pz << "\n";
    std::cout << "SAUTS " << jumps << "\n";
}
