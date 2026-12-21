#include <iostream>
#include <string>

int main()
{
    long long pas = 0;
    int images = 0;
    if (!(std::cin >> pas >> images))
        return 0;

    // avant et droite de la tete, au sol, pour chaque lacet
    const long long avantX[4] = {0, -1, 0, 1};
    const long long avantZ[4] = {-1, 0, 1, 0};
    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};

    // le decalage du joueur : on deplace le monde, jamais la tete
    long long decalageX = 0, decalageZ = 0;
    int diagonales = 0;

    for (int t = 1; t <= images; ++t)
    {
        int k = 0, n = 0;
        std::cin >> k >> n;
        k = ((k % 4) + 4) % 4;

        int x = 0, y = 0;
        for (int j = 0; j < n; ++j)
        {
            std::string fleche;
            std::cin >> fleche;
            if (fleche == "F_DROITE")
                x += 1;
            else if (fleche == "F_GAUCHE")
                x -= 1;
            else if (fleche == "F_HAUT")
                y += 1;
            else if (fleche == "F_BAS")
                y -= 1;
        }
        if (x != 0 && y != 0)
            ++diagonales;

        // l'avant suit le lacet de la tete a cette image
        decalageX += pas * (y * avantX[k] + x * droiteX[k]);
        decalageZ += pas * (y * avantZ[k] + x * droiteZ[k]);

        std::cout << t << ' ' << x << ',' << y << ' ' << decalageX << ' ' << decalageZ << '\n';
    }

    std::cout << "DECALAGE " << decalageX << ' ' << decalageZ << '\n';
    std::cout << "DIAGONALES " << diagonales << '\n';
    return 0;
}
