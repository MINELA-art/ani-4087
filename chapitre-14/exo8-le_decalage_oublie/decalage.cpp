#include <cmath>
#include <iostream>
#include <string>

// Racine carree entiere, arrondie vers le bas.
long long racineEntiere(long long n)
{
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (r > 0 && r * r > n)
        --r;
    while ((r + 1) * (r + 1) <= n)
        ++r;
    return r;
}

const long long DROITE_X[4] = {1, 0, -1, 0};
const long long DROITE_Z[4] = {0, -1, 0, 1};

// Distance et cote de la source pour un auditeur place en (x, z).
void ecouter(long long x, long long z, long long k, long long sx, long long sz,
             long long& dist, std::string& cote)
{
    const long long vx = sx - x;
    const long long vz = sz - z;
    dist = racineEntiere(vx * vx + vz * vz);
    const long long r = vx * DROITE_X[k] + vz * DROITE_Z[k];
    cote = r > 0 ? "DROITE" : (r < 0 ? "GAUCHE" : "AXE");
}

int main()
{
    long long sx = 0, sz = 0;
    if (!(std::cin >> sx >> sz))
        return 0;

    int images = 0;
    std::cin >> images;

    long long decalageX = 0, decalageZ = 0;
    long long ecartMax = 0;

    for (int t = 1; t <= images; ++t)
    {
        long long hx, hz, k, mx, mz;
        std::cin >> hx >> hz >> k >> mx >> mz;
        k = ((k % 4) + 4) % 4;

        // le deplacement s'ajoute au decalage avant tout autre calcul
        decalageX += mx;
        decalageZ += mz;

        long long distAvec = 0, distSans = 0;
        std::string coteAvec, coteSans;
        ecouter(hx + decalageX, hz + decalageZ, k, sx, sz, distAvec, coteAvec); // AVEC
        ecouter(hx, hz, k, sx, sz, distSans, coteSans);                         // SANS : l'oubli

        const long long ecart = distAvec > distSans ? distAvec - distSans : distSans - distAvec;
        if (ecart > ecartMax)
            ecartMax = ecart;

        std::cout << t << " AVEC " << distAvec << ' ' << coteAvec
                  << " SANS " << distSans << ' ' << coteSans << '\n';
    }

    std::cout << "ECART_MAX " << ecartMax << '\n';
    return 0;
}
