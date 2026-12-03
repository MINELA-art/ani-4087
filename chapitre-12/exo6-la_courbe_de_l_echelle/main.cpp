#include <iostream>
#include <string>

int main()
{
    std::string source;
    long long largeur = 0, hauteur = 0;
    if (!(std::cin >> source >> largeur >> hauteur))
        return 0;

    // le simulateur recommande une moitie de fenetre par oeil
    if (source == "SIM")
        largeur = largeur / 2;

    long long fixe = 0, parMillion = 0, budget = 0;
    int nombre = 0;
    std::cin >> fixe >> parMillion >> budget >> nombre;

    std::cout << "RECOMMANDE " << largeur << ' ' << hauteur << '\n';

    long long meilleure = -1;
    for (int i = 0; i < nombre; ++i)
    {
        long long echelle = 0;
        std::cin >> echelle;
        if (echelle < 20)
            echelle = 20;
        if (echelle > 200)
            echelle = 200;

        long long w = largeur * echelle / 100;
        long long h = hauteur * echelle / 100;
        if (w < 64)
            w = 64;
        if (h < 64)
            h = 64;

        const long long pixels = w * h;
        const long long temps = fixe + parMillion * pixels / 1000000; // division a la fin
        const bool tient = temps <= budget;

        if (tient && echelle > meilleure)
            meilleure = echelle;

        std::cout << echelle << ' ' << w << ' ' << h << ' ' << pixels << ' ' << temps
                  << (tient ? " OK" : " TROP") << '\n';
    }

    if (meilleure < 0)
        std::cout << "MEILLEURE AUCUNE\n";
    else
        std::cout << "MEILLEURE " << meilleure << '\n';
    return 0;
}
