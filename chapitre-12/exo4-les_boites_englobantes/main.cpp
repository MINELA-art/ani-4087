#include <iostream>
#include <vector>

struct Objet
{
    long long x = 0, z = 0, hx = 0, hz = 0;
};

// Tourne (x, z) de k quarts de tour.
void tourner(long long& x, long long& z, int k)
{
    const long long ancienX = x;
    const long long ancienZ = z;
    if (k == 1)
    {
        x = ancienZ;
        z = -ancienX;
    }
    else if (k == 2)
    {
        x = -ancienX;
        z = -ancienZ;
    }
    else if (k == 3)
    {
        x = -ancienZ;
        z = ancienX;
    }
}

// Vrai si les quatre coins de la boite sont dehors d'un meme bord.
bool eliminee(long long minX, long long maxX, long long minZ, long long maxZ,
              long long camX, long long camZ, int k, long long fond)
{
    const long long coinsX[4] = {minX, maxX, maxX, minX};
    const long long coinsZ[4] = {minZ, minZ, maxZ, maxZ};
    int dehorsDroit = 0, dehorsGauche = 0, dehorsFond = 0;

    for (int c = 0; c < 4; ++c)
    {
        // on retranche la camera, puis on tourne
        long long x = coinsX[c] - camX;
        long long z = coinsZ[c] - camZ;
        tourner(x, z, k);

        if (x + z > 0)
            ++dehorsDroit;
        if (z - x > 0)
            ++dehorsGauche;
        if (z < -fond)
            ++dehorsFond;
    }
    return dehorsDroit == 4 || dehorsGauche == 4 || dehorsFond == 4;
}

int main()
{
    long long fond = 0;
    int vues = 0;
    if (!(std::cin >> fond >> vues))
        return 0;

    std::vector<long long> camX(vues > 0 ? vues : 0), camZ(vues > 0 ? vues : 0);
    std::vector<int> direction(vues > 0 ? vues : 0);
    for (int j = 0; j < vues; ++j)
        std::cin >> camX[j] >> camZ[j] >> direction[j];

    int nombre = 0;
    std::cin >> nombre;
    std::vector<Objet> objets(nombre > 0 ? nombre : 0);
    for (Objet& o : objets)
        std::cin >> o.x >> o.z >> o.hx >> o.hz;

    if (vues <= 0)
    {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    for (int j = 0; j < vues; ++j)
    {
        int justesElimines = 0;
        int oubliElimines = 0;
        for (const Objet& o : objets)
        {
            // boite juste, dans l'espace du monde
            if (eliminee(o.x - o.hx, o.x + o.hx, o.z - o.hz, o.z + o.hz,
                         camX[j], camZ[j], direction[j], fond))
                ++justesElimines;
            // boite oubliee, restee a l'origine
            if (eliminee(-o.hx, o.hx, -o.hz, o.hz, camX[j], camZ[j], direction[j], fond))
                ++oubliElimines;
        }

        const int total = static_cast<int>(objets.size());
        std::cout << "VUE " << j + 1 << " JUSTE ELIMINES " << justesElimines
                  << " DESSINES " << total - justesElimines << '\n';
        std::cout << "VUE " << j + 1 << " OUBLI ELIMINES " << oubliElimines
                  << " DESSINES " << total - oubliElimines << '\n';
    }
    return 0;
}
