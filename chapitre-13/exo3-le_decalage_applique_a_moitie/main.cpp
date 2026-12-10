#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    if (!(std::cin >> n)) return 0;

    int ox = 0, oz = 0;
    for (int i = 0; i < n; ++i) {
        int dx, dz;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }
    std::cout << "DECALAGE " << ox << " " << oz << "\n";

    int tx, ty, tz, m;
    std::cin >> tx >> ty >> tz >> m;
    if (m == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    std::vector<std::string> names;
    std::vector<bool> detached;
    for (int i = 0; i < m; ++i) {
        std::string name, type;
        int x, y, z;
        std::cin >> name >> type >> x >> y >> z;

        int justX, justY, justZ;
        int halfX, halfY, halfZ;
        if (type == "S") {
            justX = x + ox - (tx + ox);
            justY = y - ty;
            justZ = z + oz - (tz + oz);
            halfX = x - (tx + ox);
            halfY = y - ty;
            halfZ = z - (tz + oz);
        } else {
            justX = x - (tx + ox);
            justY = y - ty;
            justZ = z - (tz + oz);
            halfX = justX;
            halfY = justY;
            halfZ = justZ;
        }

        std::cout << name << " JUSTE " << justX << " " << justY << " " << justZ
                  << " MOITIE " << halfX << " " << halfY << " " << halfZ << "\n";
        names.push_back(name);
        detached.push_back(type == "S" &&
                           (justX != halfX || justY != halfY || justZ != halfZ));
    }

    std::cout << "DECROCHES";
    bool found = false;
    for (int i = 0; i < m; ++i) {
        if (detached[i]) {
            std::cout << (found ? " " : " ") << names[i];
            found = true;
        }
    }
    if (!found) std::cout << " AUCUN";
    std::cout << "\n";
}
