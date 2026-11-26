#include <iostream>
#include <string>
#include <vector>

int main()
{
    long long hz = 0;
    if (!(std::cin >> hz))
        return 0;
    if (hz <= 1)
        hz = 72; // le simulateur prend 72
    const long long periode = 1000000000LL / hz;

    // sans fenetre, la pose ne bouge pas
    std::string mode;
    std::cin >> mode;
    long long pose[5] = {0, 0, 0, 1700, 0}; // LIBRE : la pose de depart
    if (mode == "FIXE")
        for (long long& v : pose)
            std::cin >> v;

    int images = 0;
    std::cin >> images;
    std::vector<long long> horlogeA(images > 0 ? images : 0);
    std::vector<long long> horlogeB(images > 0 ? images : 0);
    for (long long& h : horlogeA)
        std::cin >> h;
    for (long long& h : horlogeB)
        std::cin >> h;

    std::cout << "PERIODE " << periode << '\n';
    std::cout << "POSE " << pose[0] << ' ' << pose[1] << ' ' << pose[2] << ' '
              << pose[3] << ' ' << pose[4] << '\n';

    int premierBrut = 0;
    int premierRelatif = 0;

    for (int t = 1; t <= images; ++t)
    {
        // instant predit = horloge lue + periode
        const long long preditA = horlogeA[t - 1] + periode;
        const long long preditB = horlogeB[t - 1] + periode;
        const long long premierA = horlogeA[0] + periode;
        const long long premierB = horlogeB[0] + periode;

        const long long brut = preditB - preditA;
        const long long relatif = (preditB - premierB) - (preditA - premierA);
        const long long scripte = t * periode; // ne lit jamais l'horloge

        if (brut != 0 && premierBrut == 0)
            premierBrut = t;
        if (relatif != 0 && premierRelatif == 0)
            premierRelatif = t;

        std::cout << t << " BRUT " << brut << " RELATIF " << relatif
                  << " SCRIPTE " << scripte << '\n';
    }

    if (premierBrut == 0)
        std::cout << "BRUT IDENTIQUE\n";
    else
        std::cout << "BRUT DIFFERENT " << premierBrut << '\n';

    if (premierRelatif == 0)
        std::cout << "RELATIF IDENTIQUE\n";
    else
        std::cout << "RELATIF DIFFERENT " << premierRelatif << '\n';
    return 0;
}
