#include <cmath>
#include <cstdint>
#include <iostream>

int main() {
    std::int64_t v, dz;
    if (!(std::cin >> v >> dz)) return 0;

    int n;
    std::cin >> n;
    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    double x = 0.0, z = 0.0, distance = 0.0;
    const double pi = 3.14159265358979323846;

    for (int i = 1; i <= n; ++i) {
        int lacet, tangage, sx, sy;
        double dt;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;

        const std::int64_t deadX = sx * static_cast<std::int64_t>(sx);
        const std::int64_t deadY = sy * static_cast<std::int64_t>(sy);
        if (deadX + deadY < dz * dz) {
            std::cout << i << " " << llround(x) << " " << llround(z) << " ZONE_MORTE\n";
            continue;
        }

        const double yaw = lacet * pi / 180.0;
        const double pitch = tangage * pi / 180.0;
        double fx = -std::sin(yaw) * std::cos(pitch);
        double fz = -std::cos(yaw) * std::cos(pitch);
        const double length = std::sqrt(fx * fx + fz * fz);
        if (length <= 0.0001) {
            std::cout << i << " " << llround(x) << " " << llround(z) << " VERTICAL\n";
            continue;
        }

        fx /= length;
        fz /= length;
        const double rx = -fz;
        const double rz = fx;
        const double a = std::sqrt(static_cast<double>(deadX + deadY)) / 1000.0;
        const double m = dz / 1000.0;
        const double u = (a - m) / (1.0 - m);
        const double d = v * u * dt / 1000.0;
        const double nx = sx / (1000.0 * a);
        const double ny = sy / (1000.0 * a);
        const double px = (fx * ny + rx * nx) * d;
        const double pz = (fz * ny + rz * nx) * d;
        x += px;
        z += pz;
        distance += std::sqrt(px * px + pz * pz);

        std::cout << i << " " << llround(x) << " " << llround(z) << " MARCHE\n";
    }
    std::cout << "DISTANCE " << llround(distance) << "\n";
}
