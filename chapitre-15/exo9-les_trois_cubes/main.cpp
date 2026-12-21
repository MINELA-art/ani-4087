#include <iostream>
#include <map>
#include <string>
#include <vector>

long long valeurAbsolue(long long v)
{
    return v < 0 ? -v : v;
}

int main()
{
    long long moi = 0;
    std::string mode;
    if (!(std::cin >> moi >> mode))
        return 0;

    long long ex = 0, ey = 0, ez = 0;
    std::cin >> ex >> ey >> ez;

    int nombreCouleurs = 0;
    std::cin >> nombreCouleurs;
    std::vector<std::string> couleurs(nombreCouleurs > 0 ? nombreCouleurs : 0);
    for (std::string& c : couleurs)
        std::cin >> c;

    const long long avantX[4] = {0, -1, 0, 1};
    const long long avantZ[4] = {-1, 0, 1, 0};
    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};

    int nombre = 0;
    std::cin >> nombre;
    std::map<long long, int> rangs; // un rang, donc une couleur, par identifiant dessine
    int dessines = 0;
    bool ecranUni = false;

    for (int i = 0; i < nombre; ++i)
    {
        long long id = 0, hx = 0, hy = 0, hz = 0, k = 0;
        std::cin >> id >> hx >> hy >> hz >> k;
        k = ((k % 4) + 4) % 4;

        if (mode == "FILTRE" && id == moi)
        {
            std::cout << id << " SOI IGNORE\n"; // ne pas se dessiner soi-meme
            continue;
        }

        if (rangs.count(id) == 0)
        {
            const int rang = static_cast<int>(rangs.size());
            rangs[id] = rang;
        }
        const std::string& couleur = couleurs[static_cast<std::size_t>(rangs[id]) % couleurs.size()];

        // repere de regard sur la face avant du cube de tete
        const long long rx = hx + 100 * avantX[k];
        const long long rz = hz + 100 * avantZ[k];

        // vos yeux sont-ils dans ce cube de 180 x 220 x 200 mm ?
        const long long vx = ex - hx, vy = ey - hy, vz = ez - hz;
        const long long g = vx * droiteX[k] + vz * droiteZ[k];
        const long long f = vx * avantX[k] + vz * avantZ[k];
        if (valeurAbsolue(g) < 90 && valeurAbsolue(vy) < 110 && valeurAbsolue(f) < 100)
            ecranUni = true;

        ++dessines;
        std::cout << id << " COULEUR " << couleur << " REGARD " << rx << ' ' << hy << ' ' << rz << '\n';
    }

    std::cout << "DESSINES " << dessines << " CUBES " << 3 * dessines << '\n';
    std::cout << "ECRAN " << (ecranUni ? "UNI" : "NORMAL") << '\n';
    return 0;
}
