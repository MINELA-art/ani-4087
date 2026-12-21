#include <iostream>
#include <set>

int main()
{
    long long intervalle = 0, borne = 0;
    if (!(std::cin >> intervalle >> borne))
        return 0;

    int nombre = 0;
    std::cin >> nombre;

    std::set<long long> numeros; // chaque numero compte une seule fois
    for (int i = 0; i < nombre; ++i)
    {
        long long n = 0;
        std::cin >> n;
        numeros.insert(n);
    }

    long long recus = 0, doublons = 0, attendus = 0, perdus = 0, rafale = 0, silence = 0;
    long long centiemes = 0;

    if (!numeros.empty())
    {
        recus = static_cast<long long>(numeros.size());
        doublons = nombre - recus;
        attendus = *numeros.rbegin() - *numeros.begin() + 1;
        perdus = attendus - recus;

        // taux arrondi au centieme, une moitie vers le haut, en entiers
        centiemes = (2 * perdus * 10000 + attendus) / (2 * attendus);

        // plus longue suite de numeros absents qui se suivent
        long long precedent = *numeros.begin();
        for (long long n : numeros)
        {
            if (n - precedent - 1 > rafale)
                rafale = n - precedent - 1;
            precedent = n;
        }
        silence = (rafale + 1) * intervalle;
    }

    std::cout << "RECUS " << recus << '\n';
    std::cout << "DOUBLONS " << doublons << '\n';
    std::cout << "ATTENDUS " << attendus << '\n';
    std::cout << "PERDUS " << perdus << '\n';
    std::cout << "TAUX " << centiemes / 100 << '.' << (centiemes % 100 < 10 ? "0" : "")
              << centiemes % 100 << '\n';
    std::cout << "RAFALE " << rafale << '\n';
    std::cout << "SILENCE " << silence << '\n';
    std::cout << "VERDICT " << (silence > borne ? "FIGE" : "FLUIDE") << '\n';
    return 0;
}
