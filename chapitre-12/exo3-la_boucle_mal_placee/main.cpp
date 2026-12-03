#include <iostream>
#include <string>

int main()
{
    long long vitesse = 0, pas = 0, images = 0;
    if (!(std::cin >> vitesse >> pas >> images))
        return 0;

    int nombre = 0;
    std::cin >> nombre;

    // mm/s fois ms donne des micrometres
    const long long attendue = images * vitesse * pas;
    std::cout << "ATTENDUE " << attendue << '\n';

    int fausses = 0;
    for (int i = 1; i <= nombre; ++i)
    {
        long long yeux = 1;
        std::string place;
        long long diviseur = 1;
        std::cin >> yeux >> place >> diviseur;

        // dans la boucle des yeux, la mise a jour tourne une fois par oeil
        const long long majs = (place == "DEDANS") ? yeux : 1;

        // division a la fin, tronquee vers zero comme en C++
        const long long position = images * majs * vitesse * pas / diviseur;

        std::string verdict = "JUSTE";
        if (majs > diviseur)
            verdict = "TROP_VITE";
        else if (majs < diviseur)
            verdict = "TROP_LENT";
        if (verdict != "JUSTE")
            ++fausses;

        std::cout << i << " MAJ " << majs << " POSITION " << position << ' ' << verdict << '\n';
    }

    std::cout << "FAUSSES " << fausses << '\n';
    return 0;
}
