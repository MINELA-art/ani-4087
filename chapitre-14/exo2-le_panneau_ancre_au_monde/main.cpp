#include <cmath>
#include <cstdio>
#include <iostream>

const double PI = 3.14159265358979323846;

int main()
{
    long long pixelsLargeur = 0, champ = 1;
    if (!(std::cin >> pixelsLargeur >> champ))
        return 0;

    long long px = 0, pz = 0, nx = 0, nz = 0, h = 0;
    std::cin >> px >> pz >> nx >> nz >> h;

    int positions = 0;
    std::cin >> positions;

    const double densite = static_cast<double>(pixelsLargeur) / static_cast<double>(champ);
    int lisibles = 0;
    double plusLoin = -1.0; // plus grande distance retenue, lisible ou non

    for (int i = 1; i <= positions; ++i)
    {
        long long x = 0, z = 0;
        std::cin >> x >> z;

        const long long vx = x - px;
        const long long vz = z - pz;

        // produit scalaire : derriere le panneau ou dans son plan
        if (vx * nx + vz * nz <= 0)
        {
            std::printf("%d DOS\n", i);
            continue;
        }

        const long long carre = vx * vx + vz * vz;
        const double d = std::sqrt(static_cast<double>(carre));

        // comparaison des carres en entiers : 500 mm pile n'est pas trop pres
        if (carre < 250000)
        {
            std::printf("%d %lld TROP_PRES\n", i, std::llround(d));
            continue;
        }

        const double angle = 2.0 * std::atan(h / (2.0 * d)) * 180.0 / PI;
        const double pixels = angle * densite;

        const char* verdict = "LISIBLE";
        if (pixels < 12.0)
            verdict = "ILLISIBLE";
        else if (pixels < 20.0)
            verdict = "PENIBLE";
        else
            ++lisibles;

        if (d > plusLoin)
            plusLoin = d;

        std::printf("%d %lld %.1f %s\n", i, std::llround(d), pixels, verdict);
    }

    std::printf("LISIBLE %d SUR %d\n", lisibles, positions > 0 ? positions : 0);

    if (plusLoin < 0.0)
    {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    }
    else
    {
        const double angleMin = 20.0 / densite;
        const double m = 2.0 * plusLoin * std::tan(angleMin / 2.0 * PI / 180.0);
        std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(std::ceil(m)));
    }
    return 0;
}
