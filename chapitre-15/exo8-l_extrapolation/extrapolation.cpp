#include <cmath>
#include <iostream>
#include <string>

std::string etat(long long x, long long demiLargeur)
{
    return (x > demiLargeur || x < -demiLargeur) ? "DEHORS" : "DEDANS";
}

int main()
{
    long long borne = 0, disparition = 0, demiLargeur = 0;
    if (!(std::cin >> borne >> disparition >> demiLargeur))
        return 0;

    long long t1 = 0, x1 = 0, t2 = 0, x2 = 0;
    std::cin >> t1 >> x1 >> t2 >> x2;

    // vitesse en nombre a virgule : 1,2 mm/ms ne doit pas devenir 1
    const double vitesse = static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

    int instants = 0;
    std::cin >> instants;
    int dehorsSans = 0, dehorsAvec = 0;

    for (int i = 0; i < instants; ++i)
    {
        long long u = 0;
        std::cin >> u;
        const long long silence = u - t2;

        // sans borne : le mouvement continue sans fin
        const long long sans = std::llround(x2 + vitesse * silence);
        // avec la borne : on borne le temps ecoule, pas la position
        const long long tempsBorne = silence < borne ? silence : borne;
        const long long avec = std::llround(x2 + vitesse * tempsBorne);

        const std::string etatSans = etat(sans, demiLargeur);
        if (etatSans == "DEHORS")
            ++dehorsSans;
        std::cout << u << " SANS " << sans << ' ' << etatSans << " AVEC ";

        if (silence > disparition)
        {
            std::cout << "ABSENT\n"; // on ne dessine plus rien
        }
        else
        {
            const std::string etatAvec = etat(avec, demiLargeur);
            if (etatAvec == "DEHORS")
                ++dehorsAvec;
            std::cout << avec << ' ' << etatAvec << '\n';
        }
    }

    std::cout << "DEHORS SANS " << dehorsSans << " AVEC " << dehorsAvec << '\n';
    return 0;
}
