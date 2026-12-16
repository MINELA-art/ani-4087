#include <iostream>

// Pas tire de l'ecart : moitie tronquee vers zero, au moins 1 si l'ecart n'est pas nul.
long long pas(long long ecart)
{
    long long p = ecart / 2; // la division C++ tronque vers zero
    if (p == 0 && ecart > 0)
        p = 1;
    if (p == 0 && ecart < 0)
        p = -1;
    return p;
}

long long valeurAbsolue(long long v)
{
    return v < 0 ? -v : v;
}

int main()
{
    long long depart = 0, tolerance = 0, essais = 0;
    if (!(std::cin >> depart >> tolerance >> essais))
        return 0;

    long long lacetMonde = 0, lacetTete = 0;
    long long lectureMonde = -1, lectureTete = -1;

    for (long long t = 0; t <= essais; ++t)
    {
        if (t > 0)
        {
            // le visiteur tourne la tete d'un pas tire de l'ecart qu'il voit
            lacetMonde += pas(depart - lacetMonde);
            lacetTete += pas(depart); // ancre a la tete, l'ecart vaut toujours A
        }

        const long long ecartMonde = depart - lacetMonde;
        const long long ecartTete = depart;

        if (lectureMonde < 0 && valeurAbsolue(ecartMonde) <= tolerance)
            lectureMonde = t;
        if (lectureTete < 0 && valeurAbsolue(ecartTete) <= tolerance)
            lectureTete = t;

        std::cout << t << ' ' << lacetMonde << ' ' << ecartMonde << ' '
                  << lacetTete << ' ' << ecartTete << '\n';
    }

    if (lectureMonde < 0)
        std::cout << "MONDE JAMAIS\n";
    else
        std::cout << "MONDE LU " << lectureMonde << '\n';

    if (lectureTete < 0)
        std::cout << "TETE JAMAIS\n";
    else
        std::cout << "TETE LU " << lectureTete << '\n';
    return 0;
}
