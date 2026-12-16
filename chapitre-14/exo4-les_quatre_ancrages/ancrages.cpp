#include <iostream>
#include <string>

long long ramener(long long k)
{
    return ((k % 4) + 4) % 4;
}

// Tourne un decalage local (a, b) de k quarts de tour.
void tourner(long long a, long long b, long long k, long long& x, long long& z)
{
    if (k == 0) { x = a;  z = b; }
    if (k == 1) { x = b;  z = -a; }
    if (k == 2) { x = -a; z = -b; }
    if (k == 3) { x = -b; z = a; }
}

int main()
{
    long long mx, mz, bx, bz, tx, tz, ax, az;
    if (!(std::cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az))
        return 0;

    int images = 0;
    std::cin >> images;

    const long long avantX[4] = {0, -1, 0, 1};
    const long long avantZ[4] = {-1, 0, 1, 0};
    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};
    const std::string noms[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
    int vus[4] = {0, 0, 0, 0};

    for (int t = 1; t <= images; ++t)
    {
        long long hx, hz, hk, px, pz, pk;
        std::cin >> hx >> hz >> hk >> px >> pz >> pk;
        hk = ramener(hk);
        pk = ramener(pk);

        long long x[4], z[4];
        // au monde : le panneau ne bouge pas
        x[0] = mx;
        z[0] = mz;
        // au corps : suit la position de la tete, jamais son lacet
        x[1] = hx + bx;
        z[1] = hz + bz;
        // a la main : decalage tourne du lacet de la main
        tourner(ax, az, pk, x[2], z[2]);
        x[2] += px;
        z[2] += pz;
        // a la tete : decalage tourne du lacet de la tete
        tourner(tx, tz, hk, x[3], z[3]);
        x[3] += hx;
        z[3] += hz;

        for (int a = 0; a < 4; ++a)
        {
            const long long vx = x[a] - hx;
            const long long vz = z[a] - hz;
            const long long f = vx * avantX[hk] + vz * avantZ[hk];
            const long long g = vx * droiteX[hk] + vz * droiteZ[hk];
            const long long gAbs = g < 0 ? -g : g;
            const bool vu = f > 0 && gAbs <= f;
            if (vu)
                ++vus[a];
            std::cout << t << ' ' << noms[a] << ' ' << x[a] << ' ' << z[a]
                      << (vu ? " VU" : " HORS") << '\n';
        }
    }

    std::cout << "VU MONDE " << vus[0] << " CORPS " << vus[1] << " MAIN " << vus[2]
              << " TETE " << vus[3] << '\n';
    return 0;
}
