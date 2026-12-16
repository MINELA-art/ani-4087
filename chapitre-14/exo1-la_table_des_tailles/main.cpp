#include <cmath>
#include <cstdio>
#include <iostream>

const double PI = 3.14159265358979323846;

int main()
{
    long long pixelsLargeur = 0, champ = 1;
    if (!(std::cin >> pixelsLargeur >> champ))
        return 0;

    int nombre = 0;
    std::cin >> nombre;

    // densite en pixels par degre, sans division entiere
    const double densite = static_cast<double>(pixelsLargeur) / static_cast<double>(champ);

    int lisibles = 0;
    for (int i = 0; i < nombre; ++i)
    {
        long long h = 0, d = 0;
        std::cin >> h >> d;

        // atan travaille en radians : on convertit en degres a la sortie
        const double angle = 2.0 * std::atan(h / (2.0 * d)) * 180.0 / PI;
        const double pixels = angle * densite;

        const char* verdict = "LISIBLE";
        if (pixels < 12.0)
            verdict = "ILLISIBLE";
        else if (pixels < 20.0)
            verdict = "PENIBLE";
        else
            ++lisibles;

        // hauteur qui couvre exactement 20 pixels ; tan prend des radians
        const double angleMin = 20.0 / densite;
        const double hauteurMin = 2.0 * d * std::tan(angleMin / 2.0 * PI / 180.0);
        const long long m = static_cast<long long>(std::ceil(hauteurMin));

        std::printf("%lld %lld %.1f %s %lld\n", h, d, pixels, verdict, m);
    }

    std::printf("LISIBLES %d SUR %d\n", lisibles, nombre > 0 ? nombre : 0);
    return 0;
}
