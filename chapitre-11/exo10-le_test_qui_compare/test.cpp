#include <iostream>

int main()
{
    long long hz = 0, ipd = 0, images = 0;
    if (!(std::cin >> hz >> ipd >> images))
        return 0;

    long long x = 0, y = 0, z = 0, lacetDepart = 0, pasLacet = 0, pasX = 0;
    std::cin >> x >> y >> z >> lacetDepart >> pasLacet >> pasX;

    if (hz <= 1)
        hz = 72;
    const long long periode = 1000000000LL / hz;
    std::cout << "PERIODE " << periode << '\n';

    // la droite de la tete, vue de dessus, pour un lacet de 0, 1, 2 puis 3
    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};
    const long long demi = ipd / 2;

    for (long long t = 1; t <= images; ++t)
    {
        const long long lacet = ((lacetDepart + (t - 1) * pasLacet) % 4 + 4) % 4;
        const long long teteX = x + (t - 1) * pasX;

        const long long gx = teteX - demi * droiteX[lacet];
        const long long gz = z - demi * droiteZ[lacet];
        const long long dx = teteX + demi * droiteX[lacet];
        const long long dz = z + demi * droiteZ[lacet];

        // horloge scriptee : jamais l'heure
        const long long instant = t * periode;

        std::cout << t << " G " << gx << ' ' << y << ' ' << gz
                  << " D " << dx << ' ' << y << ' ' << dz
                  << " I " << instant << '\n';
    }
    return 0;
}
