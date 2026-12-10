#include <cmath>
#include <iostream>

int main() {
    int v, n;
    if (!(std::cin >> v >> n)) return 0;
    if (n == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    const double pi = 3.14159265358979323846;
    int plunge = 0, rise = 0, slow = 0, rollCount = 0, guard = 0;

    for (int i = 1; i <= n; ++i) {
        int yawDeg, pitchDeg, rollDeg;
        std::cin >> yawDeg >> pitchDeg >> rollDeg;
        const double yaw = yawDeg * pi / 180.0;
        const double pitch = pitchDeg * pi / 180.0;
        const double roll = rollDeg * pi / 180.0;

        const double fx = -std::cos(pitch) * std::sin(yaw);
        const double fy = std::sin(pitch);
        const double fz = -std::cos(pitch) * std::cos(yaw);
        const double ry = std::sin(roll) * std::cos(pitch);
        const double h = v * std::sqrt(fx * fx + fz * fz);
        const long long vy = llround(v * fy);
        const long long horizontal = llround(h);
        const long long ly = llround(v * ry);

        std::cout << i << " " << vy << " " << horizontal << " " << ly;
        bool none = true;
        const bool guardPose = std::sqrt(fx * fx + fz * fz) <= 0.0001;
        if (vy < 0) { std::cout << " PLONGE"; ++plunge; none = false; }
        if (vy > 0) { std::cout << " MONTE"; ++rise; none = false; }
        if (horizontal < v) { std::cout << " LENT"; ++slow; none = false; }
        if (ly != 0) { std::cout << " ROULE"; ++rollCount; none = false; }
        if (guardPose) { std::cout << " GARDE"; ++guard; none = false; }
        if (none) std::cout << " AUCUNE";
        std::cout << "\n";
    }

    std::cout << "PLONGE " << plunge << " MONTE " << rise
              << " LENT " << slow << " ROULE " << rollCount
              << " GARDE " << guard << "\n";
}
