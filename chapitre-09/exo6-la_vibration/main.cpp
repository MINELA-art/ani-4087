#include <iostream>
#include <string>

int main()
{
    int nombre = 0;
    if (!(std::cin >> nombre))
        nombre = 0;

    int bonnes = 0, longues = 0, muettes = 0;
    long long temps = 0; // peut depasser un int

    for (int i = 1; i <= nombre; ++i)
    {
        // ordre du code : amplitude, puis duree, puis frequence
        long long a = 0, d = 0, f = 0;
        std::cin >> a >> d >> f;

        const long long amplitude = a < 0 ? 0 : (a > 100 ? 100 : a);
        const std::string duree = d > 0 ? std::to_string(d) : "MIN";
        const std::string frequence = f > 0 ? std::to_string(f) : "DEFAUT";

        std::string verdict;
        if (amplitude == 0)
            verdict = "MUETTE"; // juge avant tout le reste
        else if (d < 50)
            verdict = "BREVE";
        else if (d <= 200)
            verdict = "BONNE";
        else
            verdict = "LONGUE";

        if (verdict == "BONNE")
            ++bonnes;
        if (verdict == "LONGUE")
            ++longues;
        if (verdict == "MUETTE")
            ++muettes;
        if (d > 0)
            temps += d; // MIN compte pour 0

        std::cout << i << ' ' << amplitude << ' ' << duree << ' ' << frequence << ' '
                  << verdict << '\n';
    }

    std::cout << "BONNES " << bonnes << '\n';
    std::cout << "LONGUES " << longues << '\n';
    std::cout << "MUETTES " << muettes << '\n';
    std::cout << "TEMPS " << temps << '\n';
    return 0;
}
