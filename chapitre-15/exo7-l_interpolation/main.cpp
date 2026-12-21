#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Pose
{
    long long t = 0;
    long long x = 0;
    long long lacet = 0;
};

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre) || nombre < 1)
        return 0;

    std::vector<Pose> poses(nombre);
    for (Pose& p : poses)
        std::cin >> p.t >> p.x >> p.lacet;

    int instants = 0;
    std::cin >> instants;

    double sautBrut = 0.0, sautLisse = 0.0;
    double brutAvant = 0.0, lisseAvant = 0.0;

    for (int i = 0; i < instants; ++i)
    {
        long long u = 0;
        std::cin >> u;

        // BRUT : la derniere pose recue a l'instant u, ou la premiere
        std::size_t dernier = 0;
        for (std::size_t j = 0; j < poses.size(); ++j)
            if (poses[j].t <= u)
                dernier = j;
        const Pose& brut = poses[dernier];

        // LISSE : interpolation entre les deux poses qui encadrent u
        double x = 0.0, lacet = 0.0;
        if (u <= poses.front().t)
        {
            x = static_cast<double>(poses.front().x);
            lacet = static_cast<double>(poses.front().lacet);
        }
        else if (u >= poses.back().t)
        {
            x = static_cast<double>(poses.back().x);
            lacet = static_cast<double>(poses.back().lacet);
        }
        else
        {
            const Pose& a = poses[dernier];
            const Pose& b = poses[dernier + 1];
            const double f = static_cast<double>(u - a.t) / static_cast<double>(b.t - a.t);
            x = a.x + f * (b.x - a.x);

            // le lacet passe par le chemin le plus court
            const long long ecart = (((b.lacet - a.lacet + 540) % 360) + 360) % 360 - 180;
            lacet = std::fmod(a.lacet + f * ecart, 360.0);
            if (lacet < 0.0)
                lacet += 360.0;
        }

        if (i > 0)
        {
            const double dBrut = std::fabs(brut.x - brutAvant);
            const double dLisse = std::fabs(x - lisseAvant);
            if (dBrut > sautBrut)
                sautBrut = dBrut;
            if (dLisse > sautLisse)
                sautLisse = dLisse;
        }
        brutAvant = static_cast<double>(brut.x);
        lisseAvant = x;

        std::printf("%lld BRUT %lld %lld LISSE %.1f %.1f\n", u, brut.x, brut.lacet, x, lacet);
    }

    std::printf("SAUT_MAX BRUT %.1f LISSE %.1f\n", sautBrut, sautLisse);
    return 0;
}
