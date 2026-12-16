#include <cmath>
#include <iostream>

int main()
{
    double cx = 0, cy = 0, zp = 0, largeur = 1, hauteur = 1;
    if (!(std::cin >> cx >> cy >> zp >> largeur >> hauteur))
        return 0;

    long long pixelsX = 1, pixelsY = 1;
    std::cin >> pixelsX >> pixelsY;

    int rayons = 0;
    std::cin >> rayons;

    int touches = 0;
    for (int i = 1; i <= rayons; ++i)
    {
        long long ox, oy, oz, dx, dy, dz;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // les trois refus, dans l'ordre, avant tout calcul
        if (oz <= zp)
        {
            std::cout << i << " DOS\n";
            continue;
        }
        if (dz == 0)
        {
            std::cout << i << " PARALLELE\n";
            continue;
        }
        if (dz > 0)
        {
            std::cout << i << " OPPOSE\n";
            continue;
        }

        // point touche dans le plan, en nombres a virgule
        const double t = (zp - static_cast<double>(oz)) / static_cast<double>(dz);
        const double x = ox + t * dx;
        const double y = oy + t * dy;

        // u de gauche a droite, v de haut en bas
        const double u = (x - (cx - largeur / 2.0)) / largeur;
        const double v = ((cy + hauteur / 2.0) - y) / hauteur;

        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0)
        {
            std::cout << i << " HORS\n";
            continue;
        }

        const long long colonne = static_cast<long long>(std::floor(u * pixelsX));
        const long long ligne = static_cast<long long>(std::floor(v * pixelsY));
        ++touches;
        std::cout << i << " PIXEL " << colonne << ' ' << ligne << '\n';
    }

    std::cout << "TOUCHES " << touches << " SUR " << (rayons > 0 ? rayons : 0) << '\n';
    return 0;
}
