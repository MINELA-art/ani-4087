#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Configuration
{
    std::string modele;
    double min = 1, max = 2, chute = 1;
};

double ramener(double g)
{
    if (g < 0.0)
        return 0.0;
    if (g > 1.0)
        return 1.0;
    return g;
}

double gain(const Configuration& c, double dist)
{
    if (c.modele == "INVERSE")
    {
        if (dist < c.min)
            return 1.0;
        if (dist > c.max) // a max exactement, on ne coupe pas encore
            return 0.0;
        return c.min / (c.min + c.chute * (dist - c.min));
    }
    if (c.modele == "LINEAIRE")
        return ramener(1.0 - c.chute * (dist - c.min) / (c.max - c.min));
    if (c.modele == "EXPONENTIEL")
    {
        if (dist < c.min)
            return 1.0;
        return ramener(std::pow(dist / c.min, -c.chute)); // pas de coupure au-dela de max
    }
    return 1.0; // AUCUN
}

void afficherMilliemes(long long m)
{
    std::printf("%lld.%03lld", m / 1000, m % 1000);
}

int main()
{
    int nombreConfig = 0;
    if (!(std::cin >> nombreConfig))
        return 0;

    std::vector<Configuration> configs(nombreConfig > 0 ? nombreConfig : 0);
    for (Configuration& c : configs)
    {
        long long r = 0;
        std::cin >> c.modele >> c.min >> c.max >> r;
        c.chute = r / 100.0; // pas de division entiere
    }

    int nombre = 0;
    std::cin >> nombre;
    std::vector<long long> distances(nombre > 0 ? nombre : 0);
    for (long long& d : distances)
        std::cin >> d;

    for (std::size_t i = 0; i < configs.size(); ++i)
    {
        long long plusGrand = 0, plusPetit = 0;
        for (std::size_t j = 0; j < distances.size(); ++j)
        {
            const long long g = std::llround(gain(configs[i], static_cast<double>(distances[j])) * 1000.0);
            if (j == 0 || g > plusGrand)
                plusGrand = g;
            if (j == 0 || g < plusPetit)
                plusPetit = g;
            std::printf("%zu %lld ", i + 1, distances[j]);
            afficherMilliemes(g);
            std::printf("\n");
        }

        // ecart calcule sur les gains arrondis
        std::printf("%zu ECART ", i + 1);
        afficherMilliemes(distances.empty() ? 0 : plusGrand - plusPetit);
        std::printf("\n");
    }
    return 0;
}
