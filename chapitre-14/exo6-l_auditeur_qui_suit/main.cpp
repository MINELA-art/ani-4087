#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

const double PI = 3.14159265358979323846;

// Affiche un gain donne en milliemes, avec trois chiffres apres le point.
void afficherGain(long long milliemes)
{
    std::printf("%lld.%03lld", milliemes / 1000, milliemes % 1000);
}

int main()
{
    long long hx, hy, hz, sx, sy, sz;
    if (!(std::cin >> hx >> hy >> hz >> sx >> sy >> sz))
        return 0;

    std::string mode;
    int nombre = 0;
    std::cin >> mode >> nombre;

    std::vector<long long> lacets(nombre > 0 ? nombre : 0);
    for (long long& l : lacets)
        std::cin >> l;

    // vecteur de la tete a la source, en metres
    const double vx = (sx - hx) / 100.0;
    const double vy = (sy - hy) / 100.0;
    const double vz = (sz - hz) / 100.0;
    const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool memePlace = (sx == hx && sy == hy && sz == hz);

    // plancher d'un metre : il protege l'oreille
    const double att = (dist > 1.0) ? 1.0 / dist : 1.0;

    std::vector<std::pair<long long, long long>> couples;

    for (int i = 0; i < nombre; ++i)
    {
        // FIGEE : l'auditeur garde le premier lacet, c'est l'oubli de l'orientation
        const long long lacetAuditeur = (mode == "FIGEE") ? lacets[0] : lacets[i];
        const double l = lacetAuditeur * PI / 180.0;

        double g = 1.0, d = 1.0;
        if (!memePlace)
        {
            const double c = (vx * std::cos(l) - vz * std::sin(l)) / dist;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        const char* cote = "INCERTAIN";
        if (d > 1.3 * g)
            cote = "DROITE";
        else if (g > 1.3 * d)
            cote = "GAUCHE";

        const long long gArrondi = std::llround(g * 1000.0);
        const long long dArrondi = std::llround(d * 1000.0);

        bool nouveau = true;
        for (const auto& c : couples)
            if (c.first == gArrondi && c.second == dArrondi)
                nouveau = false;
        if (nouveau)
            couples.push_back({gArrondi, dArrondi});

        std::printf("%lld ", lacets[i]); // la ligne affiche toujours le lacet lu
        afficherGain(gArrondi);
        std::printf(" ");
        afficherGain(dArrondi);
        std::printf(" %s\n", cote);
    }

    std::printf("DIFFERENTES %d\n", static_cast<int>(couples.size()));
    return 0;
}
